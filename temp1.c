#include<stdio.h>
#include<stdlib.h>
#include<pthread.h>
#include<unistd.h>
pthread_mutex_t lock1,lock2;
void *process1(void *arg)
{
    pthread_mutex_lock(&lock1);
    printf("procress1 has acquired lock1\n");
    sleep(1);
    pthread_mutex_lock(&lock2);
    printf("The process 1 is waiting for lock2\n");
    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
}
void *process2(void *arg)
{
    pthread_mutex_lock(&lock2);
    printf("procress2 has acquired lock2\n");
    sleep(1);
    pthread_mutex_lock(&lock1);
    printf("The process 2 is waiting for lock1\n");
    pthread_mutex_unlock(&lock1);
    pthread_mutex_unlock(&lock2);
}
int main()
{
    pthread_t t1,t2;
    pthread_mutex_init(&lock1,NULL);
    pthread_mutex_init(&lock2,NULL);

    pthread_create(&t1,NULL,process1,NULL);
    pthread_create(&t2,NULL,process2,NULL);

    pthread_join(t1,NULL);
    pthread_join(t2,NULL);

    pthread_mutex_destroy(&lock1);
    pthread_mutex_destroy(&lock2);

    return 0;
}