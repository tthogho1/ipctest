#include "message_queue.h"
#include <signal.h>

static int msgid = -1;
static int message_count = 0;

// シグナルハンドラー
void signal_handler(int sig) {
    printf("\nReceived signal %d. Processed %d messages.\n", sig, message_count);
    if (msgid != -1) {
        cleanup_queue(msgid);
    }
    exit(0);
}

int main() {
    key_t key;
    struct message msg;
    
    printf("=== Message Queue Demo Consumer ===\n");
    
    // シグナルハンドラーを設定
    signal(SIGINT, signal_handler);
    signal(SIGTERM, signal_handler);
    
    // キーを生成してメッセージキューを作成
    key = create_key();
    msgid = create_message_queue(key);
    
    printf("Message queue opened with ID: %d\n", msgid);
    printf("Waiting for messages...\n");
    printf("----------------------------------------\n");
    
    while (1) {
        // メッセージを受信
        if (receive_message(msgid, &msg, 1) > 0) {
            message_count++;
            
            // 終了メッセージかチェック
            if (strcmp(msg.msg_text, "terminate") == 0) {
                printf("Termination message received.\n");
                break;
            }
            
            printf("[%d] Received: %s\n", message_count, msg.msg_text);
        }
    }
    
    printf("----------------------------------------\n");
    printf("Consumer processed %d messages.\n", message_count);
    
    cleanup_queue(msgid);
    printf("Consumer process completed.\n");
    return 0;
}