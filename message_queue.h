#ifndef MESSAGE_QUEUE_H
#define MESSAGE_QUEUE_H

#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>

#define MAX_MESSAGE_SIZE 256
#define PROJECT_ID 1234

// メッセージ構造体
struct message {
    long msg_type;                      // メッセージタイプ
    char msg_text[MAX_MESSAGE_SIZE];    // メッセージ本文
};

// 関数プロトタイプ
key_t create_key(void);
int create_message_queue(key_t key);
int send_message(int msgid, long msg_type, const char* text);
int receive_message(int msgid, struct message* msg, long msg_type);
void cleanup_queue(int msgid);

#endif