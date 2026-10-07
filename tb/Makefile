# cocotb Makefile (cocotb 1.x / 2.x, Icarus Verilog 12+)
#
#   make                  end-to-end test of main.sv (default DATA_W=64)
#   make DATA_W=8|128     same at another AXI4-Stream width
#   make TOP=book         randomized order-book stress test (15k messages)
#   make TOP=arb          legacy packet-level A/B arbiter test (rtl/legacy)
#   make sweep            all of the above + latency comparison table
#   make clean_all        remove all build products
SIM           ?= icarus
TOPLEVEL_LANG ?= verilog
RTL_DIR       ?= $(PWD)/../rtl
TOP           ?= main
DATA_W        ?= 64

COMPILE_ARGS  += -g2012

ifeq ($(TOP),arb)
  TOPLEVEL         = arbiter_axis
  MODULE           = test_arbiter_axis
  VERILOG_SOURCES  = $(RTL_DIR)/legacy/arbiter_axis.sv
  COMPILE_ARGS    += -P$(TOPLEVEL).DATA_W=$(DATA_W)
else ifeq ($(TOP),book)
  TOPLEVEL         = order_book
  MODULE           = test_order_book
  VERILOG_SOURCES  = $(RTL_DIR)/order_book.sv
else
  TOPLEVEL         = main
  MODULE           = test_main
  VERILOG_SOURCES  = $(RTL_DIR)/itch_parser_axis.sv $(RTL_DIR)/msg_dedup.sv \
                     $(RTL_DIR)/order_book.sv $(RTL_DIR)/main.sv
  COMPILE_ARGS    += -P$(TOPLEVEL).DATA_W=$(DATA_W)
endif

COCOTB_TOPLEVEL      = $(TOPLEVEL)
COCOTB_TEST_MODULES  = $(MODULE)
SIM_BUILD            = sim_build_$(TOP)_$(DATA_W)
COCOTB_RESULTS_FILE  = results_$(TOP)_$(DATA_W).xml
export DECISIONS_CSV ?= decisions_$(DATA_W)bit.csv

include $(shell cocotb-config --makefiles)/Makefile.sim

.PHONY: sweep clean_all
sweep:
	rm -f latency.jsonl
	for w in 8 64 128; do \
	  $(MAKE) --no-print-directory DATA_W=$$w LAT_JSON=$(PWD)/latency.jsonl || exit 1; \
	done
	$(MAKE) --no-print-directory TOP=book || exit 1
	$(MAKE) --no-print-directory TOP=arb || exit 1
	python3 latency_report.py latency.jsonl

clean_all:
	rm -rf sim_build_* results_*.xml decisions_*.csv latency.jsonl __pycache__
