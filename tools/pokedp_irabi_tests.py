#!/usr/bin/env python3
"""Tests for tools/pokedp_irabi.py (two units of IR text; no clang): python3 tools/pokedp_irabi_tests.py"""
import os, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pokedp_irabi as I  # noqa: E402

DEFS = '''define dso_local void @Toggle(i32 noundef %0, i32 noundef %1) #0 {
  ret void
}
define dso_local noundef i8 @Level(ptr noundef %0) #0 {
  ret i8 0
}
define internal void @Own(i32 noundef %0) #0 {
  ret void
}
'''
USE = '''define dso_local void @Use(ptr noundef %0) #0 {
  %2 = call i32 @Level(ptr noundef %0)
  %3 = trunc i32 %2 to i8
  call void @Toggle(i32 noundef 1, i8 noundef %3)
  call void @"\\01Toggle"(i32 noundef 1, i32 noundef 0)
  call void @Own(i8 noundef %3)
  %4 = call i32 @Level(ptr noundef getelementptr inbounds (i8, ptr @x, i64 4))
  call void %0(i8 noundef 1, ptr @Toggle)
  ret void
}
define internal void @Own(i8 noundef %0) #0 {
  ret void
}
'''
rows = I.compare([I.unit(DEFS), I.unit(USE)])
assert rows == {('NARROW', 'Toggle', 1, 8, 32): 1, ('RET', 'Level', 'return', 32, 8): 1}, rows
print('ok rows')
