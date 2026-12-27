"""Offline checks for the verified Git-to-Portboard handoff."""
from pathlib import Path
from tempfile import TemporaryDirectory
from types import SimpleNamespace
import unittest
from unittest.mock import patch

import refresh_native_board as board


class Checkpoint(unittest.TestCase):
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
