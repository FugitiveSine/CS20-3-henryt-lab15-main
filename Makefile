all: bin/program.out

build/COVIDTestOrder.o: src/COVIDTestOrder.cpp include/COVIDTestOrder.hpp include/StreetAddress.hpp
	@mkdir -p build
	g++ -I include -c src/COVIDTestOrder.cpp -o build/COVIDTestOrder.o
build/hashing.o: src/hashing.cpp include/hashing.hpp
	@mkdir -p build
	g++ -I include -c src/hashing.cpp -o build/hashing.o
build/Timer.o: src/Timer.cpp include/Timer.hpp
	@mkdir -p build
	g++ -I include -c src/Timer.cpp -o build/Timer.o
build/main.o: include/USPSsim.hpp include/COVIDTestOrder.hpp include/HashTableOpen.hpp include/UnsortedArrayDictionary.hpp include/Timer.hpp include/BinaryArrayBased.hpp
	@mkdir -p build
	g++ -I include -c src/main.cpp -o build/main.o
bin/program.out: build/COVIDTestOrder.o build/hashing.o build/Timer.o build/main.o
	@mkdir -p bin
	g++ -I include build/COVIDTestOrder.o build/hashing.o build/Timer.o build/main.o -o bin/program.out
run: bin/program.out
	bin/program.out
clean:
	rm -rf build bin
.PHONY: run clean all

