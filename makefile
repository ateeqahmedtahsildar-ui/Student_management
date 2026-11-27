CC      = gcc
LDFLAGS = -lm

TARGET  = student
SRCS    = stud_main.c stud_add.c stud_del.c stud_show.c stud_mod.c stud_save.c
OBJS    = $(SRCS:.c=.o)
HEADER  = student.h

.PHONY: all run clean rebuild

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC)  -o $@ $^ $(LDFLAGS)

%.o: %.c $(HEADER)
	$(CC)  -c $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) 

rebuild: clean all
