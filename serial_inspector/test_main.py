import unittest

from main import parse_fault_line


class ParseFaultLineTests(unittest.TestCase):
    def test_parses_complete_fault_snapshot(self):
        self.assertEqual(
            parse_fault_line(b"fault:1\t1\t10\t3:flt\r"),
            (1, 1, 10, 3),
        )

    def test_rejects_unknown_frame_prefix(self):
        with self.assertRaises(ValueError):
            parse_fault_line(b"unknown:1\t1\t10\t3:flt\r")

    def test_rejects_incomplete_frame(self):
        with self.assertRaises(ValueError):
            parse_fault_line(b"fault:1\t1\t10:flt\r")

    def test_rejects_non_numeric_fields(self):
        with self.assertRaises(ValueError):
            parse_fault_line(b"fault:1\tactive\t10\t3:flt\r")


if __name__ == "__main__":
    unittest.main()
