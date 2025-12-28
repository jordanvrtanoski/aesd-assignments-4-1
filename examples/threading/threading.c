#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <time.h>

// Optional: use these functions to add debug or error prints to your application
#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

void sleep_ms(long ms)
{
    struct timespec ts;
    ts.tv_sec  = ms / 1000;
    ts.tv_nsec = (ms % 1000) * 1000000L;

    nanosleep(&ts, NULL);
}

void* threadfunc(void* thread_param)
{

    // TODO: wait, obtain mutex, wait, release mutex as described by thread_data structure
    // hint: use a cast like the one below to obtain thread arguments from your parameter
    //struct thread_data* thread_func_args = (struct thread_data *) thread_param;
    
    struct thread_data* thread_func_args = (struct thread_data *) thread_param;

    // First we wait
    sleep_ms(thread_func_args->wait_to_obtain_ms);

    // now we get the lock
    int rc = pthread_mutex_lock(thread_func_args->lock);
    if (rc != 0) {
        // rc contains the errno that will tell us what went wrong
        switch (rc) {
            case EINVAL:
                ERROR_LOG("pthread_mutex_lock: invalid mutex");
                break;
            case EDEADLK:
                ERROR_LOG("pthread_mutex_lock: deadlock detected");
                break;
            default:
                ERROR_LOG("Failed to obtain mutex lock");
        }
    } else {
        // We got the lock, now we can work on the thread_data
        // now time to sleep again
        sleep_ms(thread_func_args->wait_to_release_ms);
        thread_func_args->thread_complete_success = true;
        // Work is done, we can release the lock
        pthread_mutex_unlock(thread_func_args->lock);
    }
    return thread_param;
}


bool start_thread_obtaining_mutex(pthread_t *thread, pthread_mutex_t *mutex,int wait_to_obtain_ms, int wait_to_release_ms)
{
    /**
     * TODO: allocate memory for thread_data, setup mutex and wait arguments, pass thread_data to created thread
     * using threadfunc() as entry point.
     *
     * return true if successful.
     *
     * See implementation details in threading.h file comment block
     */
    struct thread_data *thread_func_args = malloc(sizeof(struct thread_data));
    if (thread_func_args == NULL) {
        ERROR_LOG("malloc failed");
        return false;
    }
    thread_func_args->lock = mutex;
    thread_func_args->wait_to_obtain_ms = wait_to_obtain_ms;
    thread_func_args->wait_to_release_ms = wait_to_release_ms;
    thread_func_args->thread_complete_success = false;

    int rc = pthread_create(thread, NULL, threadfunc, thread_func_args);
    if (rc != 0) {
        ERROR_LOG("Failed to create thread");
        return false;
    }
    return true;
}

