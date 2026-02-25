#include<unistd.h>
#include<sys/types.h>
#include<stdio.h>
#include<sys/wait.h>
#include<stdlib.h>
#include<time.h>
#include<limits.h>

int main()
{
    int arr[20];
    int i;
    int fd[2];
    pid_t p;
    int parentMin, childMin, overallMin;

    srand(time(NULL));

    printf("Array elements:\n");
    for(i=0;i<20;i++)
    {
        arr[i]=rand()%100;
        printf("%d ",arr[i]);
    }
    printf("\n");

    pipe(fd);

    p=fork();

    if(p==0)
    {
        close(fd[0]);

        childMin=INT_MAX;
        for(i=10;i<20;i++)
        {
            if(arr[i]<childMin)
                childMin=arr[i];
        }

        printf("I am child having id %d\n",getpid());
        printf("My parent's id is %d\n",getppid());
        printf("Minimum of second half is %d\n",childMin);

        write(fd[1],&childMin,sizeof(childMin));
        close(fd[1]);
        exit(0);
    }
    else
    {
        close(fd[1]);

        parentMin=INT_MAX;
        for(i=0;i<10;i++)
        {
            if(arr[i]<parentMin)
                parentMin=arr[i];
        }

        read(fd[0],&childMin,sizeof(childMin));

        wait(NULL);

        printf("My child's id is %d\n",p);
        printf("I am parent having id %d\n",getpid());
        printf("Minimum of first half is %d\n",parentMin);

        if(parentMin<childMin)
            overallMin=parentMin;
        else
            overallMin=childMin;

        printf("Minimum received from child is %d\n",childMin);
        printf("Overall minimum of array is %d\n",overallMin);

        close(fd[0]);
    }

    printf("Common area of code\n");
    return 0;
}
