#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/neutrino.h>

#include "msg_def.h"

int main(int argc, char *argv[])
{
    if(argc < 4){
        printf("Usage:\n");
        printf("Create: client pid chid 1 id name balance\n");
        printf("Transfer: client pid chid 2 from to amount\n");
        printf("View: client pid chid 3\n");
        printf("Balance: client pid chid 4 id\n");
        printf("Deposit: client pid chid 5 id amount\n");
        printf("Withdraw: client pid chid 6 id amount\n");
        printf("Logs: client pid chid 7\n");
        printf("Delete: client pid chid 8 id\n");
        return 1;
    }

    int server_pid = atoi(argv[1]);
    int server_chid = atoi(argv[2]);

    int coid = ConnectAttach(0, server_pid, server_chid, 0, 0);

    if(coid == -1){
        perror("ConnectAttach");
        return 1;
    }

    bank_msg_t msg;
    bank_reply_t reply;

    int type = atoi(argv[3]);
    msg.msg_type = type;

    if(type == CREATE_ACCOUNT){
        msg.account_id = atoi(argv[4]);
        strcpy(msg.name, argv[5]);
        msg.balance = atoi(argv[6]);
    }
    else if(type == TRANSFER_MONEY){
        msg.from_id = atoi(argv[4]);
        msg.to_id = atoi(argv[5]);
        msg.amount = atoi(argv[6]);
    }
    else if(type == CHECK_BALANCE){
        msg.account_id = atoi(argv[4]);
    }
    else if(type == DEPOSIT_MONEY){
        msg.account_id = atoi(argv[4]);
        msg.amount = atoi(argv[5]);
    }
    else if(type == WITHDRAW_MONEY){
        msg.account_id = atoi(argv[4]);
        msg.amount = atoi(argv[5]);
    }
    else if(type == DELETE_ACCOUNT){
        msg.account_id = atoi(argv[4]);
    }

    MsgSend(coid, &msg, sizeof(msg), &reply, sizeof(reply));

    printf("Status: %d\n", reply.status);
    printf("Message: %s\n", reply.message);

    if(type == CHECK_BALANCE && reply.status == STATUS_SUCCESS){
        printf("Balance: %d\n", reply.value);
    }

    return 0;
}
