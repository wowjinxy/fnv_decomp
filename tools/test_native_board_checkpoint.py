"""Offline checks for the verified Git-to-Portboard handoff."""
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import refresh_native_board as board


class Checkpoint(unittest.TestCase):
    def test_duplicate_free_link(self):
        prefix = (b'a.obj : error LNK2001: unresolved external symbol _foo\n'
                  b'b.obj : error LNK2019: unresolved external symbol _bar referenced in function _main\n')
        duplicate = b'c.obj : error LNK2005: _baz already defined in a.obj\n'
        final = b'FalloutNV-x86.exe : fatal error LNK1120: 2 unresolved externals\n'
        with TemporaryDirectory() as tmp, patch.object(board, 'recipe', return_value=([], {})), \
                patch.object(board, 'startup_frontier', return_value={'stops': []}):
            def read(data):
                (Path(tmp) / 'link.log').write_bytes(data)
                return board.totals(board.project(Path(tmp), board.digest(data)))
            self.assertEqual(read(prefix + final)['duplicates'], 0)
            self.assertEqual(read(prefix + duplicate + final)['duplicate_occurrences'], 1)
            for invalid in (prefix, prefix + duplicate, prefix + final + final,
                            prefix + b'c.obj : error LNK2005: unknown\n' + final,
                            prefix + final.replace(b'2 unresolved', b'1 unresolved')):
                with self.subTest(invalid=invalid), self.assertRaises(ValueError):
                    read(invalid)

    previous = '### Earlier Win32\n  Link log SHA256: ' + 'a' * 64 + '.'
    log = b'test link'
    entry = '\n\n### Next Win32\n  Link log SHA256: ' + board.digest(log) + '.'

    def test_only_fresh_append(self):
        old = self.previous
        self.assertEqual(board.ledger_digest(old, old + self.entry), board.digest(self.log))
        for bad in (old, 'changed' + old + self.entry, old + self.entry * 2,
                    old + self.entry.replace('Win32', 'x64'),
                    old + self.entry.replace(board.digest(self.log), 'a' * 64),
                    old + self.entry + '\nmore'):
            with self.subTest(bad=bad), self.assertRaises(ValueError):
                board.ledger_digest(old, bad)

    def test_pinned_log(self):
        sha = 'b' * 40
        def git(*args):
            return {('rev-parse', 'HEAD'): sha,
                    ('status', '--porcelain'): '',
                    ('rev-list', '--parents', '-1', sha): sha + ' ' + 'c' * 40,
                    ('show', sha + '^:SYMBOL_RECONCILIATION_LEDGER.md'): self.previous,
                    ('show', sha + ':SYMBOL_RECONCILIATION_LEDGER.md'): self.previous + self.entry,
                    ('show', '-s', '--format=%s', sha): 'Measured change'}[args]
        with patch.object(board, 'git', git), TemporaryDirectory() as tmp:
            args = SimpleNamespace(link=Path(tmp), change=None)
            log = args.link / 'link.log'
            log.write_bytes(b'old link')
            with self.assertRaisesRegex(ValueError, 'does not match'):
                board.from_git(args)
            log.write_bytes(self.log)
            board.from_git(args)
            self.assertEqual((args.commit, args.sha256, args.change),
                             (sha, board.digest(self.log), 'Measured change'))


if __name__ == '__main__':
    unittest.main()
