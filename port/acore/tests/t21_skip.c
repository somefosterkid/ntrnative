/* ac_ch_skip (the headless runs' no-output block, AcoreState.skip_out) against ac_ch_run: the same k steps of a channel must leave
 * the same run state, position, start delay, timer, due steps and busy bit, over random formats, repeat modes, timer reloads, lengths
 * and block sizes. The sample values are not compared: skip makes none. */
#include "act.h"
#include <string.h>

#define DATA 0x02100000u
#define CH(n, r) (0x04000400u + 0x10u * (n) + (r))
#define CNT(fmt, rep) (0x80000000u | (u32)(fmt) << 29 | (u32)(rep) << 27 | 0x007F0000u | 0x7Fu)

static u32 rng_state = 12345;
static u32 rnd(u32 n) {
  rng_state ^= rng_state << 13, rng_state ^= rng_state >> 17, rng_state ^= rng_state << 5;
  return rng_state % n;
}

static void start(AcoreState *s, int fmt, int rep, u32 tmr, u32 pnt, u32 len) {
  act_reg(s, CH(0, AC_CH_SAD), DATA, 4);
  act_reg(s, CH(0, AC_CH_TMR), tmr, 2);
  act_reg(s, CH(0, AC_CH_PNT), pnt, 2);
  act_reg(s, CH(0, AC_CH_LEN), len, 4);
  act_reg(s, CH(0, AC_CH_CNT), CNT(fmt, rep), 4);
}

/* the whole core: skip_out on against off, with channels, a looping and a one-shot capture unit; run in chunks of random length */
ACT_TEST(p21_skip_core_state) {
  static u8 data[4096];
  for (int i = 0; i < (int)sizeof data; i++) data[i] = (u8)(i * 29 + 5);
  for (int trial = 0; trial < 30; trial++) {
    AcoreState *a = act_state_hw(), *b = act_state_hw();
    b->skip_out = 1;
    a->hq = b->hq = trial & 1;
    AcoreState *st[2] = {a, b};
    u32 tmr = 0xFC00 + rnd(0x400), len = 2 + rnd(30), cl = 1 + rnd(60), oneshot = rnd(2) ? 4u : 0u;
    for (int i = 0; i < 2; i++) {
      AcoreState *s = st[i];
      act_mem(s, DATA, data, sizeof data);
      act_reg(s, AC_REG_SOUNDCNT, 0x807F, 2);
      for (int c = 0; c < 3; c++) {
        act_reg(s, CH(c, AC_CH_SAD), DATA, 4);
        act_reg(s, CH(c, AC_CH_TMR), c == 1 ? 0xFC00 : tmr + (u32)c * 16, 2);
        act_reg(s, CH(c, AC_CH_PNT), 0, 2);
        act_reg(s, CH(c, AC_CH_LEN), len + (u32)c * 3, 4);
        act_reg(s, CH(c, AC_CH_CNT), CNT(c % 2, c == 2 ? 2 : 1), 4);
      }
      act_reg(s, AC_REG_SNDCAP0DAD, DATA + 0x800, 4);
      act_reg(s, AC_REG_SNDCAP0LEN, cl, 2);
      act_reg(s, AC_REG_SNDCAP0CNT, 0x80 | oneshot, 1);
    }
    for (int blk = 0; blk < 10; blk++) {
      u64 cyc = 1024 * (u64)(1 + (rnd(3) == 0 ? rnd(3000) : rnd(100)));
      act_run(a, cyc);
      act_run(b, cyc);
      int ok = 1;
      for (int c = 0; c < 3; c++) {
        AC_P01Ch *x = &a->p01.ch[c], *y = &b->p01.ch[c];
        ok = ok && x->run == y->run && x->pos == y->pos && x->delay == y->delay && (!x->run || (x->timer == y->timer && x->due == y->due));
      }
      ok = ok && a->p05.u[0].running == b->p05.u[0].running && a->p05.u[0].pos == b->p05.u[0].pos && a->p05.u[0].ticks == b->p05.u[0].ticks &&
           a->io[AC_REG_SNDCAP0CNT] == b->io[AC_REG_SNDCAP0CNT] && ac_ch_reg32(a, 2, AC_CH_CNT) == ac_ch_reg32(b, 2, AC_CH_CNT) &&
           ac_ch_reg32(a, 0, AC_CH_CNT) == ac_ch_reg32(b, 0, AC_CH_CNT);
      if (!ok) act_fail(__FILE__, __LINE__, "trial %d blk %d: core state differs (tmr %x len %u cap len %u oneshot %u)", trial, blk, tmr, len, cl, oneshot);
      if (!ok) return;
    }
  }
}

ACT_TEST(p21_skip_matches_run) {
  static u8 data[4096];
  for (int i = 0; i < (int)sizeof data; i++) data[i] = (u8)(i * 37 + 11);
  s32 out[4096];
  AcoreState *a = act_state_hw(), *b = act_state_hw();
  act_mem(a, DATA, data, sizeof data);
  act_mem(b, DATA, data, sizeof data);
  for (int trial = 0; trial < 6000; trial++) {
    act_reg(a, CH(0, AC_CH_CNT), 0, 4); /* stopped, then started again below */
    act_reg(b, CH(0, AC_CH_CNT), 0, 4);
    int fmt = (int)rnd(4), rep = (int)rnd(3);
    a->hq = b->hq = (int)rnd(2); /* Enhanced or not: the same state */
    u32 tmr = rnd(4) == 0 ? rnd(0x10000) : 0xF800 + rnd(0x800);
    if (rnd(8) == 0) tmr = 0xFFFF;
    u32 pnt = rnd(3) == 0 ? rnd(12) : 0, len = 1 + rnd(40);
    if (fmt == AC_FMT_PSG) pnt = 0, len = 1;
    start(a, fmt, rep, tmr, pnt, len);
    start(b, fmt, rep, tmr, pnt, len);
    for (int blk = 0; blk < 12; blk++) {
      int k = 1 + (int)(rnd(3) == 0 ? rnd(2000) : rnd(40));
      if (k > 4096) k = 4096;
      ac_ch_run(a, 0, out, k);
      ac_ch_skip(b, 0, (u64)k);
      AC_P01Ch *x = &a->p01.ch[0], *y = &b->p01.ch[0];
      int ok = x->run == y->run && x->dead == y->dead && (!x->run || x->due == y->due) && x->delay == y->delay && (!x->run || x->timer == y->timer) &&
               ((ac_ch_reg32(a, 0, AC_CH_CNT) >> 31) == (ac_ch_reg32(b, 0, AC_CH_CNT) >> 31));
      if (fmt != AC_FMT_PSG) ok = ok && x->pos == y->pos;
      if (!ok)
        act_fail(__FILE__, __LINE__, "trial %d fmt %d rep %d tmr %x pnt %u len %u blk %d k %d: run %d/%d pos %u/%u timer %u/%u delay %d/%d due %d/%d",
                 trial, fmt, rep, tmr, pnt, len, blk, k, x->run, y->run, x->pos, y->pos, x->timer, y->timer, x->delay, y->delay, x->due, y->due);
      if (!ok) return;
    }
  }
}
