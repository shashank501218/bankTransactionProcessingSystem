#ifndef MSG_DEF_H
#define MSG_DEF_H

// Operations
#define CREATE_ACCOUNT   1
#define TRANSFER_MONEY   2
#define VIEW_ACCOUNTS    3
#define CHECK_BALANCE    4
#define DEPOSIT_MONEY    5
#define WITHDRAW_MONEY   6
#define VIEW_LOGS        7
#define DELETE_ACCOUNT   8

// Status
#define STATUS_SUCCESS            0
#define STATUS_ACCOUNT_NOT_FOUND -1
#define STATUS_INSUFFICIENT_FUNDS -2
#define STATUS_DUPLICATE_ACCOUNT -3
#define STATUS_INVALID_INPUT     -4

typedef struct {
    int msg_type;

    int account_id;
    char name[50];
    int balance;

    int from_id;
    int to_id;
    int amount;

} bank_msg_t;

typedef struct {
    int status;
    int value;
    char message[100];
} bank_reply_t;

#endif
