#!/bin/bash
# Usage: run_synth.sh <top> <tag> [param=value ...]
# Synthesises <top> for Xilinx UltraScale+ (yosys synth_xilinx) and reports
# the longest register-to-register path (logic levels) and resources.
set -e
TOP=$1; TAG=$2; shift 2
RTL=../rtl
OUT=out/$TAG; mkdir -p out
sv2v $RTL/itch_parser_axis.sv $RTL/msg_dedup.sv $RTL/order_book.sv \
     $RTL/main.sv $RTL/legacy/arbiter_axis.sv $RTL/legacy/hft_strategy.sv > $OUT.v
CHP=""
for p in "$@"; do CHP="$CHP -set ${p%%=*} ${p#*=}"; done
yosys -q -l $OUT.log -p "
  read_verilog -sv $OUT.v
  $( [ -n "$CHP" ] && echo "chparam $CHP $TOP" )
  hierarchy -top $TOP
  synth_xilinx -family xcup -flatten ${SYNTH_OPTS} -top $TOP
  tee -o $OUT.stat stat
  write_json $OUT.json
" >/dev/null
echo "$TAG done"
