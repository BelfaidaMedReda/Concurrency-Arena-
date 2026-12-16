#include <threads.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "prod-consumer.h"


typedef struct message {
    int content;
} msg;


enum { N = 3, MAX_VAL = 100 };

int ilec = 0;
int iecr = 0;

msg buffer[N];
int nb_msg = 0;

mtx_t mtx;
cnd_t fprod, fconso;

msg generate_random_msg(void) {
    msg random_msg = {
        .content = rand() % MAX_VAL
    };
    return random_msg;
}


void sleep_ms(long milliseconds) {
    struct timespec ts = {
        .tv_sec = milliseconds / 1000,
        .tv_nsec = (milliseconds % 1000) * 1000000
    };

    thrd_sleep(&ts, NULL);
}

// Ces fonctions sont appelées avec le mutex détenu.

void write_msg(const msg* new_msg) {
    buffer[iecr] = *new_msg;
    iecr = (iecr + 1) % N;
    nb_msg++;
}

msg read_msg(void) {
    msg curr_msg = buffer[ilec];
    ilec = (ilec + 1) % N;
    nb_msg--;
    return curr_msg;
}

void produce(const msg* new_msg) {
    mtx_lock(&mtx);

    while (nb_msg >= N) {
        cnd_wait(&fprod, &mtx);
    }

    write_msg(new_msg);

    printf("Writing a message into the buffer: %d\n",
           new_msg->content);

    cnd_signal(&fconso);

    mtx_unlock(&mtx);
}

void consume(void) {
    mtx_lock(&mtx);

    while (nb_msg == 0) {
        cnd_wait(&fconso, &mtx);
    }

    msg consumed_msg = read_msg();

    printf("Consumed a message from the buffer: %d\n",
           consumed_msg.content);

    cnd_signal(&fprod);

    mtx_unlock(&mtx);
}


int thread_produce(void* args) {
    thread_args* used_args = (thread_args*)args;
    printf("Producer %d started \n", used_args->id);
    for (int i = 0; i < used_args->num_msg; i++) {
        const msg random_msg =  generate_random_msg();
        produce(&random_msg);
        sleep_ms(used_args->delay_ms);
    }
    return 0;
}

int thread_consume(void* args) {
    thread_args* used_args = (thread_args*)args;
    printf("Consumer %d started \n", used_args->id);
    for (int i = 0; i < used_args->num_msg; i++) {
        consume();
        sleep_ms(used_args->delay_ms);   
    }
    return 0;
}


int thread_single_produce(void* args) {
    const char* name = (const char*) args;
    printf("%s started \n", name);
    for (int i = 0; i < 6; i++) {
        const msg random_msg =  generate_random_msg();
        produce(&random_msg);
        sleep_ms(100);
    }
    return 0;
}

int thread_single_consume(void* args) {
    const char* name = (const char*) args;
    printf("%s started \n", name);
    for (int i = 0; i < 6; i++) {
        consume();
        sleep_ms(500);   
    }
    return 0;
}