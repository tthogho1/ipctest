#include "message_queue.h"

int main() {
    key_t key;
    int msgid;
    char input[MAX_MESSAGE_SIZE];
    
    printf("=== Message Queue Sender ===\n");
    
    // キーを生成してメッセージキューを作成
    key = create_key();
    msgid = create_message_queue(key);
    
    printf("Message queue created with ID: %d\n", msgid);
    printf("Type messages to send (type 'quit' to exit):\n");
    
    while (1) {
        printf("Enter message: ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;
        }
        
        // 改行文字を削除
        input[strcspn(input, "\n")] = '\0';
        
        // 終了条件
        if (strcmp(input, "quit") == 0) {
            break;
        }
        
        // メッセージを送信（メッセージタイプ1を使用）
        if (send_message(msgid, 1, input) == 0) {
            printf("Message sent: %s\n", input);
        }
    }
    
    printf("Sender process terminating...\n");
    return 0;
}