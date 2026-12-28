#!/bin/sh
# Robots play the whole game on a computer, through the same buttons you use. Run it from the top folder: sh test/run.sh
set -e; mkdir -p out /tmp/gates
for t in gates story walk near wins calls again leave clara oldsave fuzz glide climb; do gcc -O2 -DHOST -w -o out/$t test/$t.c main/gfx.c main/text.c -lm; done
for s in 1 2 3; do ./out/gates $s 1 0 2 | tail -1; ./out/gates 1$s 0 1 2 | tail -1; done      # wandering, quitting and coming back
./out/story 0 1 0 0 1 | tail -1      # just the story
./out/story 1 3 1 1 1 | tail -1      # finding everything
./out/walk | tail -2; ./out/glide | tail -1; ./out/climb | tail -2; ./out/near; ./out/wins; ./out/calls 360; ./out/again; ./out/leave; ./out/oldsave; ./out/fuzz 1
