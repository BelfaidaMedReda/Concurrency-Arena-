#include "prod-consumer.h"
#include <stdio.h>

int main() {

    printf("Simulating 2 Producers &  2 Consumers \n");

    thrd_t producers[2];
    thrd_t consumers[2];

    thread_args producers_args[2] = {
        {1, 6, 100},
        {2, 6, 100}
    };

    thread_args consumers_args[2] = {
        {1, 6, 500},
        {2, 6, 500}
    };


    // Initialisation 
    mtx_init(&mtx, mtx_plain);
    cnd_init(&fprod);
    cnd_init(&fconso);

    for (int i = 0; i < 2; i++){
        thrd_create(&consumers[i], thread_consume, (void*) &consumers_args[i]);
        thrd_create(&producers[i], thread_produce, (void*) &producers_args[i]);
    }
    for (int i = 0; i < 2; i++){
        thrd_join(consumers[i], NULL);
        thrd_join(producers[i], NULL);
    }

    // Release
    cnd_destroy(&fprod);
    cnd_destroy(&fconso);
    mtx_destroy(&mtx);

    return 0;
}