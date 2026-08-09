bin/siunx: src/siunx.cxx
	mkdir -p bin
	c++ -Wall $^ -o $@

.PHONY: clean

clean:
	rm -f bin/*
