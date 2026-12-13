#!/usr/bin/env python3
"""tools/dp_vendor_tests.py: which paths of the D/P fork tools/dp_vendor.py keeps (no clone needed)."""
import os, sys, unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dp_vendor  # noqa: E402


class Keep(unittest.TestCase):
    def test_kept(self):
        for p in ['arm9/src/main.c', 'arm9/asm/CPS_network.s', 'arm9/overlays/overlay_5/asm/x.s', 'arm9/arm9.lsf',
                  'arm7/global.inc', 'include/nitro/os.h', 'layer/string.h', 'plat/split/plat_a.c', 'plat/src/x.c',
                  'plat/include/x/y.h', 'plat/notwin/ov05_021E279C.h', 'plat/bw/lib/z.c', 'plat/hg/src/field/weather_manager.c',
                  'plat/hg/build/heartgold.us/files/msgdata/msg/msg_0197.h']:
            self.assertTrue(dp_vendor.keep(p), p)

    def test_left_out(self):
        for p in ['tools/dp/dp_transfer.py', 'tools/nitrogfx/main.c', 'files/a/narc_0000.bin', 'graphics/x.png',
                  'plat/build/res/text/bank/x.json', 'plat/build/generated/abilities.h',
                  'plat/subprojects/NitroSDK-4.2.30001/include/nitro.h', 'plat/hg/subprojects/x/y.c',
                  'plat/hg/build/heartgold.us/subprojects/NitroSDK-4.2.30001/gen/nitro/fx/fx_const.h',
                  'plat/names/x.h', 'plat/units.tsv', 'plat/plat.mk', 'plat/force_active.txt', 'arm9/Makefile',
                  'arm9/pokediamond.us.sha1', 'Makefile', 'rom.rsf']:
            self.assertFalse(dp_vendor.keep(p), p)


class Notes(unittest.TestCase):
    def test_fix_notes(self):
        rd, mnt = b'rou' + b'nd', b'/mn' + b't/c/'   # (spelt out so the public scrub does not read this file as a note)
        f = {'a.c': b'x(); /* also 24 lines (' + rd + b' 37) */\n`h`); ' + rd + b' 37: the address\n// to D/P (see ' + mnt
             + b'a/b.md); never\nint ' + rd + b' 3;\n', 'a.s': b'(' + rd + b' 37)\n'}
        self.assertEqual(dp_vendor.fix_notes(f), 3)
        self.assertEqual(f['a.c'], b'x(); /* also 24 lines */\n`h`); the address\n// to D/P; never\nint ' + rd + b' 3;\n')
        self.assertEqual(f['a.s'], b'(' + rd + b' 37)\n')


if __name__ == '__main__':
    unittest.main()
