#ifdef _WIN32
    #include <windows.h>
    #include <stdio.h>
    // Windows alternative implementation needed
    // TODO: Implement Windows message queue functionality
    #define MAX_MESSAGE_SIZE 256
    typedef int key_t;
    struct message { int type; char text[MAX_MESSAGE_SIZE]; };
    key_t create_key() { return 1234; }
    int create_message_queue(key_t key) { return 1; }
    int send_message(int msgid, int type, const char* text) { printf("WIN32 stub: %s\n", text); return 0; }
    void usleep(int microseconds) { Sleep(microseconds / 1000); }
#else
    #include "message_queue.h"
    #include <time.h>
    #include <unistd.h>
#endif

int main() {
    key_t key;
    int msgid;
    struct message msg;
    char messages[][MAX_MESSAGE_SIZE] = {
        "Hello from producer!",
        "Message number 1",
        "Message number 2", 
        "Message number 3",
        "This is a test message",
        "Final message"
    };
    int num_messages = sizeof(messages) / sizeof(messages[0]);
    
    printf("=== Message Queue Demo Producer ===\n");
    
    // キーを生成してメッセージキューを作成
    key = create_key();
    msgid = create_message_queue(key);
    
    printf("Message queue created with ID: %d\n", msgid);
    printf("Sending %d messages...\n", num_messages);
    
    // 複数のメッセージを送信
    for (int i = 0; i < num_messages; i++) {
        if (send_message(msgid, 1, messages[i]) == 0) {
            printf("[%d] Sent: %s\n", i + 1, messages[i]);
        }
        
        // 少し待機
        usleep(500000); // 0.5秒
    }
    
    // 終了メッセージを送信
    send_message(msgid, 1, "terminate");
    printf("Termination message sent.\n");
    
    printf("Producer process completed.\n");
    return 0;
}