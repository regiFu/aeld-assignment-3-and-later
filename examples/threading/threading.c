#include "threading.h"
#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>

// Optional: use these functions to add debug or error prints to your application
#define DEBUG_LOG(msg,...)
//#define DEBUG_LOG(msg,...) printf("threading: " msg "\n" , ##__VA_ARGS__)
#define ERROR_LOG(msg,...) printf("threading ERROR: " msg "\n" , ##__VA_ARGS__)

void* threadfunc(void* thread_param)
{

    // TODO: wait, obtain mutex, wait, release mutex as described by thread_data structure
    // hint: use a cast like the one below to obtain thread arguments from your parameter
    //struct thread_data* thread_func_args = (struct thread_data *) thread_param;
    struct thread_data *thread_func_args = (struct thread_data *) thread_param;
    // Wait for number of millisceond
    usleep(thread_func_args->wait_to_obtain_ms*1000);
    int rc;

    // Lock the mutex
    rc = pthread_mutex_lock(thread_func_args->mutex);
    if (rc != 0) {
        ERROR_LOG("Error: pthread_mutex_lock failed with %d", rc);
        thread_func_args->thread_complete_success = false;
        return thread_param;
    }
    // Wait for number of millisceonds
    usleep(thread_func_args->wait_to_release_ms*1000);
    // Release mutex
    rc = pthread_mutex_unlock(thread_func_args->mutex);
    if (rc != 0) {
        ERROR_LOG("Error: pthread_mutex_unlock failed with %d", rc);
        thread_func_args->thread_complete_success = false;
        return thread_param;
    }

    thread_func_args->thread_complete_success = true;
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
    struct thread_data *inputs = malloc(sizeof(struct thread_data));
    if (inputs == NULL) {
        ERROR_LOG("Error: malloc failed to allocate memory for thread data");
        return false;
    }

    inputs->mutex = mutex;
    inputs->wait_to_obtain_ms = wait_to_obtain_ms;
    inputs->wait_to_release_ms = wait_to_release_ms;
    inputs->thread_complete_success = false;

    int ret;
    ret = pthread_create(thread, NULL, threadfunc, (void *)inputs);
    if (ret != 0) {
        ERROR_LOG("Error: pthread failed to create with %d", ret);
        free(inputs);
        return false;
    }
    
    return true;
}

