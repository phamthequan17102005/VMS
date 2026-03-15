CC = gcc
CFLAGS = -Iinclude -Wall
OBJS = src/main.c src/inventory.c src/system_utils.c

WMS_App: $(OBJS)
	$(CC) $(CFLAGS) -o WMS_App $(OBJS)

clean:
	rm -f WMS_App
