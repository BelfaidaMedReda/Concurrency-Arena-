#ifndef PROD_CONSUMER_H
#define PROD_CONSUMER

#include <threads.h>

typedef struct {
    int id;
    int num_msg;
    int delay_ms;
} thread_args; 



extern mtx_t mtx;
extern cnd_t fprod, fconso;

extern int thread_single_produce(void* args);
extern int thread_single_consume(void* args);

extern int thread_produce(void* args);
extern int thread_consume(void* args);

#endif