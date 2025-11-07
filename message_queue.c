#include "message_queue.h"

// キーを生成
key_t create_key(void) {
    key_t key = ftok(".", PROJECT_ID);
    if (key == -1) {
        perror("ftok failed");
        exit(EXIT_FAILURE);
    }
    return key;
}

// メッセージキューを作成
int create_message_queue(key_t key) {
    int msgid = msgget(key, IPC_CREAT | 0666);
    if (msgid == -1) {
        perror("msgget failed");
        exit(EXIT_FAILURE);
    }
    return msgid;
}

// メッセージを送信
int send_message(int msgid, long msg_type, const char* text) {
    struct message msg;
    
    msg.msg_type = msg_type;
    strncpy(msg.msg_text, text, MAX_MESSAGE_SIZE - 1);
    msg.msg_text[MAX_MESSAGE_SIZE - 1] = '\0';
    
    if (msgsnd(msgid, &msg, strlen(msg.msg_text) + 1, 0) == -1) {
        perror("msgsnd failed");
        return -1;
    }
    
    return 0;
}

// メッセージを受信
int receive_message(int msgid, struct message* msg, long msg_type) {
    ssize_t bytes_received = msgrcv(msgid, msg, MAX_MESSAGE_SIZE, msg_type, 0);
    
    if (bytes_received == -1) {
        perror("msgrcv failed");
        return -1;
    }
    
    return (int)bytes_received;
}

// メッセージキューをクリーンアップ
void cleanup_queue(int msgid) {
    if (msgctl(msgid, IPC_RMID, NULL) == -1) {
        perror("msgctl failed");
    } else {
        printf("Message queue cleaned up successfully\n");
    }
}