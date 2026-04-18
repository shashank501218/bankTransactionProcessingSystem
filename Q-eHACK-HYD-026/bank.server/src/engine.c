#include <stdio.h>
#include <string.h>
#include "engine.h"

typedef struct {
    int id;
    char name[50];
    int balance;
} Account;

Account accounts[10];
int count = 0;

// logging
char logs[50][100];
int log_count = 0;
int txn_id = 1000;

void add_log(const char *text){
    if(log_count < 50){
        strcpy(logs[log_count], text);
        log_count++;
    }
}

int find_account(int id){
    for(int i=0;i<count;i++){
        if(accounts[i].id == id)
            return i;
    }
    return -1;
}

void process_request(bank_msg_t *msg, bank_reply_t *reply){

    // CREATE
    if(msg->msg_type == CREATE_ACCOUNT){

        if(find_account(msg->account_id) != -1){
            reply->status = STATUS_DUPLICATE_ACCOUNT;
            strcpy(reply->message, "Duplicate account");
        }
        else{
            accounts[count].id = msg->account_id;
            strcpy(accounts[count].name, msg->name);
            accounts[count].balance = msg->balance;
            count++;

            char log[100];
            sprintf(log,"TXN#%d [CREATE] ID:%d", txn_id++, msg->account_id);
            add_log(log);

            reply->status = STATUS_SUCCESS;
            strcpy(reply->message, "Account created");
        }
    }
    // VIEW ACCOUNTS
    else if(msg->msg_type == VIEW_ACCOUNTS){

        printf("\n--- ACCOUNTS ---\n");

        if(count == 0){
            printf("No accounts found\n");
        } else {
            for(int i = 0; i < count; i++){
                printf("ID: %d | Name: %s | Balance: %d\n",
                       accounts[i].id,
                       accounts[i].name,
                       accounts[i].balance);
            }
        }

        reply->status = STATUS_SUCCESS;
        strcpy(reply->message, "Accounts displayed");
    }

    // TRANSFER
    else if(msg->msg_type == TRANSFER_MONEY){

        int from = find_account(msg->from_id);
        int to = find_account(msg->to_id);

        if(from == -1 || to == -1){
            reply->status = STATUS_ACCOUNT_NOT_FOUND;
        }
        else if(accounts[from].balance < msg->amount){
            reply->status = STATUS_INSUFFICIENT_FUNDS;
        }
        else{
            accounts[from].balance -= msg->amount;
            accounts[to].balance += msg->amount;

            char log[100];
            sprintf(log,"TXN#%d [TRANSFER] %d->%d %d",
                    txn_id++, msg->from_id, msg->to_id, msg->amount);
            add_log(log);

            reply->status = STATUS_SUCCESS;
            strcpy(reply->message, "Transfer done");
        }
    }

    // BALANCE
    else if(msg->msg_type == CHECK_BALANCE){

        int idx = find_account(msg->account_id);

        if(idx == -1){
            reply->status = STATUS_ACCOUNT_NOT_FOUND;
        }
        else{
            reply->status = STATUS_SUCCESS;
            reply->value = accounts[idx].balance;
            strcpy(reply->message, "Balance fetched");
        }
    }

    // DEPOSIT
    else if(msg->msg_type == DEPOSIT_MONEY){

        int idx = find_account(msg->account_id);

        if(idx == -1){
            reply->status = STATUS_ACCOUNT_NOT_FOUND;
        }
        else{
            accounts[idx].balance += msg->amount;

            char log[100];
            sprintf(log,"TXN#%d [DEPOSIT] ID:%d +%d",
                    txn_id++, msg->account_id, msg->amount);
            add_log(log);

            reply->status = STATUS_SUCCESS;
            strcpy(reply->message, "Deposit done");
        }
    }

    // WITHDRAW
    else if(msg->msg_type == WITHDRAW_MONEY){

        int idx = find_account(msg->account_id);

        if(idx == -1){
            reply->status = STATUS_ACCOUNT_NOT_FOUND;
        }
        else if(accounts[idx].balance < msg->amount){
            reply->status = STATUS_INSUFFICIENT_FUNDS;
        }
        else{
            accounts[idx].balance -= msg->amount;

            char log[100];
            sprintf(log,"TXN#%d [WITHDRAW] ID:%d -%d",
                    txn_id++, msg->account_id, msg->amount);
            add_log(log);

            reply->status = STATUS_SUCCESS;
            strcpy(reply->message, "Withdraw done");
        }
    }

    // VIEW LOGS
    else if(msg->msg_type == VIEW_LOGS){

        printf("\n--- LOGS ---\n");
        for(int i=0;i<log_count;i++){
            printf("%s\n", logs[i]);
        }

        reply->status = STATUS_SUCCESS;
        strcpy(reply->message, "Logs printed");
    }

    else{
        reply->status = STATUS_INVALID_INPUT;
        strcpy(reply->message, "Invalid request");
    }
}
