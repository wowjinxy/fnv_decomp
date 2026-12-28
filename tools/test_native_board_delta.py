"""Startup changes must be reviewed by both name and diagnostic kind."""
import unittest

from refresh_native_board import check_delta


class StartupReview(unittest.TestCase):
    def test_single_retired_caller(self):
        old = [['audio', 'unresolved', 2, True, ['startup', 'other']]]
        new = [['audio', 'unresolved', 1, False, ['other']]]
        pair = ('audio', 'startup')
        self.assertEqual(check_delta(old, new, [], startup_departures=[pair]), 0)
        for review in ([], [pair, pair], [('audio', 'other')], [('unknown', 'startup')]):
            with self.assertRaises(ValueError):
                check_delta(old, new, [], startup_departures=review)
        for bad in (old, [], [['audio', 'unresolved', 2, False, ['other']]],
                    [['audio', 'unresolved', 1, False, ['another']]],
                    [['audio', 'duplicate', 1, False, ['other']]]):
            with self.assertRaises(ValueError):
                check_delta(old, bad, [], startup_departures=[pair])
        with self.assertRaises(ValueError):
            check_delta(old, new, [], ['audio'], startup_departures=[pair])

    def test_newly_reachable(self):
        old = [['ctor', 'duplicate', 1, True], ['lock', 'unresolved', 4, False]]
        new = [['lock', 'unresolved', 4, True]]
        self.assertEqual(check_delta(old, new, [], [], ['ctor'], ['lock']), 0)
        for changes in ([], ['ctor'], ['lock', 'lock'], ['lock', 'unseen']):
            with self.assertRaises(ValueError):
                check_delta(old, new, [], [], ['ctor'], changes)
        for prior in (old[:1], old[:1] + new, old[:1] + [['lock', 'duplicate', 4, False]]):
            with self.assertRaises(ValueError):
                check_delta(prior, new, [], [], ['ctor'], ['lock'])

    def test_duplicate(self):
        before = [['ctor', 'duplicate', 2, True], ['dependency', 'unresolved', 4, True]]
        after = before[1:]
        self.assertEqual(check_delta(before, after, [], [], ['ctor']), 0)
        self.assertEqual(check_delta(before, [], [], ['dependency'], ['ctor']), 0)
        for missing, duplicates in (([], []), (['ctor'], []), ([], ['other']), ([], ['ctor', 'ctor'])):
            with self.assertRaises(ValueError):
                check_delta(before, after, [], missing, duplicates)
        for changed in (before, [], after + [['ctor', 'duplicate', 1, False]],
                        after + [['new', 'unresolved', 1, False]]):
            with self.assertRaises(ValueError):
                check_delta(before, changed, [], [], ['ctor'])


if __name__ == '__main__':
    unittest.main()
