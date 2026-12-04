#include "threads.h"
#include "time.h"
#include "stdio.h"
#include "stdlib.h"
#include "stdbool.h"

int counter = 10;
bool done = false;
mtx_t counter_mutex;

int printloop(void *) {
    char *line = (char*) malloc(256*sizeof(char));
    size_t size;
	
    while(getline(&line, &size, stdin) >= 0) {
        mtx_lock(&counter_mutex);
        counter = counter + 2;
        mtx_unlock(&counter_mutex);
    }
    free(line);
    done = true;
    return 0;
}

int main() {
    struct timespec ts;
    int score = 0;
    thrd_t id;

    printf("This is a silly game. Your score depends on how long you can keep the\n");
    printf("numbers from getting to zero by pressing Enter. (Holding it down is\n");
    printf("cheating!)\n");
	
    ts.tv_sec = 0;
    ts.tv_nsec = 100000000;
	
    mtx_init(&counter_mutex, mtx_plain);
    thrd_create(&id, printloop, NULL);
	
    while(done == false) {
        mtx_lock(&counter_mutex);
        counter = counter - 1;
        mtx_unlock(&counter_mutex);
		
        score = score + 1;
		
        printf("counter is: %d\n", counter);
		
        thrd_sleep(&ts, NULL);
		
        if (counter <= 0) {
            done = true;
        }
    }
	
    printf("score: %d\n", score);
	
    return 0;
}
