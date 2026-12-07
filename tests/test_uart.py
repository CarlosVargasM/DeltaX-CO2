import unittest
from capture_mhz_uart import parse_frame
class UARTTests(unittest.TestCase):
    def test_good_frame(self):
        self.assertEqual(parse_frame(bytes.fromhex("FF 86 01 F4 47 00 00 00 D1")),500)
    def test_invalid_frame(self):
        with self.assertRaises(ValueError): parse_frame(bytes.fromhex("FF 86 01 F4 47 00 00 00 D0"))
        with self.assertRaises(ValueError): parse_frame(b"")
