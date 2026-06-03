OBJ:=$(patsubst %.c,%.o,$(wildcard *.c))
inverted.exe:$(OBJ)
	gcc -o $@ $^
%.o:%.c
	gcc -c $<
clean:
	rm *.exe *.o