CPP_FLAGS=-g -Wall -fsanitize=address
CPP_FILES=Embedding.cpp Embedding.hpp InvalidDimensionsException.hpp
TARGETS=test1 test2 test3 test4 test5 test6 test7 test8

all: $(TARGETS)

test%: test%.cpp $(CPP_FILES)
	g++ $(CPP_FLAGS) $< Embedding.cpp -o $@
	
clean: 
	-rm -rf $(TARGETS)
	-rm *.out

out:
	./test1 > test1.out
	diff -urN test1.std test1.out
	./test2 > test2.out
	diff -urN test2.std test2.out
	./test3 > test3.out
	diff -urN test3.std test3.out
	./test4 > test4.out
	diff -urN test4.std test4.out
	./test5 > test5.out
	diff -urN test5.std test5.out
	./test6 > test6.out
	diff -urN test6.std test6.out
	./test7 > test7.out
	diff -urN test7.std test7.out
	./test8 > test8.out
	diff -urN test8.std test8.out

