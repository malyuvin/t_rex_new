all:
	mkdir build
	cd build && cmake ..
	cd build && cmake --build .

start:
	/home/maluvin/Gera/cmake-sfml-project/build/bin/main
	
clean:
	rm -rf build