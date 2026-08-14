SUBDIRS = a1_synth a2_l24 a3_pearson a4_zcr

.PHONY: all test clean

all:
	@for d in $(SUBDIRS); do $(MAKE) -C $$d; done

test:
	@for d in $(SUBDIRS); do $(MAKE) -C $$d test; done

clean:
	@for d in $(SUBDIRS); do $(MAKE) -C $$d clean; done
