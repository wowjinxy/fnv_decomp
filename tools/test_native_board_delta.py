"""Startup removals must be reviewed by both name and diagnostic kind."""
import unittest

from refresh_native_board import check_delta


class StartupReview(unittest.TestCase):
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
