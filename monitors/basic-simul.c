#include "prod-consumer.h"
#include <stdio.h>

int main() {

    printf("Simulating  Producer Consumer \n");

    // Initialisation 
    mtx_init(&mtx, mtx_plain);
    cnd_init(&fprod);
    cnd_init(&fconso);

    thrd_t producer;
    void* threadProducer = (void *) "Producer thread";

    thrd_t consumer;
    void * threadConsumer = (void *) "Consumer thread";

    thrd_create(&consumer, thread_consume, threadConsumer);
    thrd_create(&producer, thread_produce, threadProducer);

    thrd_join(consumer, NULL);
    thrd_join(producer, NULL);

    // Release
    cnd_destroy(&fprod);
    cnd_destroy(&fconso);
    mtx_destroy(&mtx);

    return 0;
}