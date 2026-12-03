CC ?= cc
CFLAGS ?= -Wall -Wextra
.PHONY: all clean
all: course-manager
course-manager: main.c course.h student.h
	$(CC) $(CFLAGS) main.c -o $@
clean:
	rm -f course-manager students-output.txt
