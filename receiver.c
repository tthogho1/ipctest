#include "message_queue.h"
#include <signal.h>

static int msgid = -1;

// シグナルハンドラー（Ctrl+C対応）
void signal_handler(int sig) {
    printf("\nReceived signal %d. Cleaning up...\n", sig);
    if (msgid != -1) {
        cleanup_queue(msgid);
    }
    exit(0);
}

int main() {
    key_t key;
    struct message msg;
    
    printf("=== Message Queue Receiver ===\n");
    
    // シグナルハンドラーを設定
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // キーを生成してメッセージキューを作成
    key = create_key();
    msgid = create_message_queue(key);
    
    printf("Message queue opened with ID: %d\n", msgid);
    printf("Waiting for messages... (Press Ctrl+C to exit)\n");
    
    while (1) {
        // メッセージを受信（メッセージタイプ1を受信）
        if (receive_message(msgid, &msg, 1) > 0) {
            printf("Received message: %s\n", msg.msg_text);
            
            // 特定のメッセージで終了
            if (strcmp(msg.msg_text, "terminate") == 0) {
                printf("Termination message received. Exiting...\n");
                break;
            }
        }
    }
    
    cleanup_queue(msgid);
    printf("Receiver process terminating...\n");
    return 0;
}