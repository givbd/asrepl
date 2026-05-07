all:
	gcc ./*.c -o asrepl.b -Wall -lm 2> error.log
	echo "errors are in error.log"
debug:
	gcc ./*.c -o asrepl.b -g -Wall -lm 
static:
	gcc ./*.c -o asrepl.b -Wall -lm -static
