#include <stdio.h>
#include <sys/neutrino.h>
#include <unistd.h>

#include "msg_def.h"
#include "engine.h"
#include <errno.h>
int main()
{
    int chid = ChannelCreate(0);
    int rcvid;

    bank_msg_t msg;
    bank_reply_t reply;

    printf("Server PID: %d\n", getpid());
    printf("Channel ID: %d\n", chid);

    while(1){

        rcvid = MsgReceive(chid, &msg, sizeof(msg), NULL);

        if(rcvid == -1){
            perror("MsgReceive");
            continue;
        }

        process_request(&msg, &reply);

        MsgReply(rcvid, EOK, &reply, sizeof(reply));
    }

    return 0;
}
