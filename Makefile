
CC = clang
CFLAGS = -Wall -Isokol
LDFLAGS = -lX11 -lXi -lXcursor -lGL -ldl -lm 
OBJS = sokol_impl.o main.o

app: $(OBJS)
	$(CC) -o app $(OBJS) $(LDFLAGS)

sokol_impl.o: src/sokol_impl.c
	$(CC) $(CFLAGS) -c src/sokol_impl.c -o sokol_impl.o

main.o: src/main.c
	$(CC) $(CFLAGS) -c src/main.c -o main.o

run: app
	@./app

test: src/test.c
	$(CC) src/test.c -o test

clean:
	rm -f *.o app test

.PHONY: compile_flags.txt sokol

compile_flags.txt:
	@echo "rebuilding compile flags"
	@clang -E -x c - -v < /dev/null 2>&1 | grep '^ /' | awk '{print "-I"$$1}' > compile_flags.txt
	@echo $(CFLAGS) | tr ' ' '\n' >> $@

sokol:
	mkdir -p sokol
	wget -O sokol/sokol_gfx.h https://raw.githubusercontent.com/floooh/sokol/refs/heads/master/sokol_gfx.h
	wget -O sokol/sokol_app.h https://raw.githubusercontent.com/floooh/sokol/refs/heads/master/sokol_app.h
	wget -O sokol/sokol_glue.h https://raw.githubusercontent.com/floooh/sokol/refs/heads/master/sokol_glue.h
	wget -O sokol/sokol_time.h https://raw.githubusercontent.com/floooh/sokol/refs/heads/master/sokol_time.h
