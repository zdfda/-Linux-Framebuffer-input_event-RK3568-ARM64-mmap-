snap: draw.o env.o fb.o snap.o food.o control_forward.o main.o time.o
	aarch64-linux-gnu-g++ *.o -o $@ -pthread
env.o: env.cpp fb.h draw.h env.h snap.h food.h time.o
	aarch64-linux-gnu-g++ -c env.cpp
draw.o: draw.cpp fb.h draw.h
	aarch64-linux-gnu-g++ -c draw.cpp
fb.o: fb.cpp fb.h
	aarch64-linux-gnu-g++ -c fb.cpp
snap.o: snap.cpp snap.h env.h draw.h
	aarch64-linux-gnu-g++ -c snap.cpp
food.o: food.cpp food.h
	aarch64-linux-gnu-g++ -c food.cpp
control_forward.o: control_forward.cpp
	aarch64-linux-gnu-g++ -c control_forward.cpp
time.o: time.cpp
	aarch64-linux-gnu-g++ -c time.cpp
main.o: main.cpp env.cpp fb.h draw.h env.h control_forward.h time.h
	aarch64-linux-gnu-g++ -c main.cpp
clean:
	rm *.o