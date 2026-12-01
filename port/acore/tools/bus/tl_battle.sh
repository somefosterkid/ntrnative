#!/bin/bash
# BWPORT_TICKLOG run of a Black wild battle (tools/plays/black/snd1-battle) at Battle speed 1 and 4, Music at normal speed on:
# once a wall second the sequencer ticks each driver slot ran (j joined, m frame clock, f music clock) + seqlog lines (each sequence start with its bus class).
# Run from the repo root (offloaded: this file is shipped with the job); reads: build/snd1w/*.tl
mkdir -p build/snd1w
run() {
  export BWPORT_TICKLOG=1 BWPORT_SNDLOG=1 BWPORT_BATTLESPEED=$2 BWPORT_GAMESPEED=$3 BWPORT_MUSICNORMAL=$4
  python3 tools/port_run.py --play black/snd1-battle --realtime --skip 1 --dir build/port/run_$1 2>&1 | tail -1
  grep "ticklog\|seqlog\|battle speed\|wild encounter" build/port/run_$1/out/log.txt > build/snd1w/$1.tl
}
nice ninja 2>&1 | tail -1
run bs1 1 1 on
run bs4 4 1 on
wc -l build/snd1w/*.tl
