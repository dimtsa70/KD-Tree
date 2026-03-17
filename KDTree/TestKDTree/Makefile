CPP_FLAGS=-g -Wall -fsanitize=address

CPP_FILES=Embedding.cpp KDNode.cpp KDTree.cpp
OBJ_FILES=Embedding.o   KDNode.o   KDTree.o Distance.o

TARGETS=test1 test2 test3 test4 test5a test5b test6a test6b

all: $(TARGETS)

#.PRECIOUS: %.o

%.o: %.cpp %.hpp
	g++ $(CPP_FLAGS) $< -c

test%: test%.cpp $(OBJ_FILES)
	g++ $(CPP_FLAGS) $< $(OBJ_FILES) -o $@
	
clean: 
	-rm -rf $(TARGETS)
	-rm *.out

out:
	./test1  > test1.out
	diff -urN test1.out test1.out
	./test2  > test2.out
	diff -urN test2.std test2.out
	./test3  > test3.out
	diff -urN test3.std test3.out
	./test4  > test4.out
	diff -urN test4.std test4.out
	./test5a > test5a.out
	diff -urN test5a.std test5a.out
	./test5b > test5b.out
	diff -urN test5b.out test5b.out
	./test6a > test6a.out
	diff -urN test6a.std test6a.out
	./test6b > test6b.out
	diff -urN test6b.std test6b.out
