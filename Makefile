all:
	gcc ./*.c -o asrepl -Wall -lm 2> error.log
	echo "errors are in error.log"
debug:
	gcc ./*.c -o asrepl -g -Wall -lm 
static:
	gcc ./*.c -o asrepl -Wall -lm -static
