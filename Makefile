CC = gcc
CFLAGS = -Wall -Wextra -std=c99
TARGET1 = sender
TARGET2 = receiver
TARGET3 = demo_producer
TARGET4 = demo_consumer
SOURCES = message_queue.c

all: $(TARGET1) $(TARGET2) $(TARGET3) $(TARGET4)

$(TARGET1): sender.c $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET1) sender.c $(SOURCES)

$(TARGET2): receiver.c $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET2) receiver.c $(SOURCES)

$(TARGET3): demo_producer.c $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET3) demo_producer.c $(SOURCES)

$(TARGET4): demo_consumer.c $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET4) demo_consumer.c $(SOURCES)

clean:
	rm -f $(TARGET1) $(TARGET2) $(TARGET3) $(TARGET4)

demo: $(TARGET3) $(TARGET4)
	@echo "Run 'make run-demo' to start the demonstration"

run-demo:
	@echo "Starting demo consumer in background..."
	./$(TARGET4) &
	@sleep 1
	@echo "Starting demo producer..."
	./$(TARGET3)

.PHONY: all clean demo run-demo