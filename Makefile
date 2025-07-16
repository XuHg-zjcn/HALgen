PROGS = parse

all: $(PROGS)

parse: parse.tab.c data.c
	gcc $^ -o $@

%.tab.c: %.y
	bison $<

clean:
	rm $(PROGS) *.tab.c
