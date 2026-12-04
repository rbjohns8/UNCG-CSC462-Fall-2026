#include <pthread.h>
#include <semaphore.h>

sem_t our_semaphore;
int x = 1;

void* thread_function(void* arg) {
	/* Locks the semaphore */
    sem_wait(&our_semaphore);
	
    /* Critical region where shared data is accessed
       Perform some operations with shared data */
	if (x & 1 == 0) x++;
	else x--;
	
	/* Unlocks the semaphore */
    sem_post(&our_semaphore);
	
    return NULL;
}

int main() {
    pthread_t thread1, thread2;

	/* Initialize the semaphore with an initial value of 1 */
    sem_init(&our_semaphore, 0, 1); 
	
    pthread_create(&thread1, NULL, thread_function, NULL);
    pthread_create(&thread2, NULL, thread_function, NULL);
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
	
	/* Destroy the semaphore */
    sem_destroy(&our_semaphore);
	
    return 0;
}
