#include <stdio.h>
#include <time.h>
#include "lageometry.h"

//#define PTHREAD
//#define FORK
//#define INTMX
#define MXSIZE 100

#ifdef FORK
#define NAME "Fork"
#include <unistd.h>
#include <sys/wait.h>
#elifdef PTHREAD
#define NAME "pThread"
#include <pthread.h>
#else
#define NAME "Normal"
//12657.268ms
//11295.663ms
#endif

lag::Dmatrixf a;
lag::Dmatrixf b;
lag::Dmatrixf c;

void * threadFunction(void * arg){
	lag::MxChunk * chunk = (lag::MxChunk *)arg;
	lag::multiplyMxPartial(a, b, c, *chunk);
    printf("%d, %d, %d, %d\n", chunk->x_end, chunk->x_start, chunk->y_end, chunk->y_start);

    return nullptr;
}

void runTest(){
	const int noofch = 4;
    lag::MxChunk chunks[noofch];
    for(int i = 0; i < noofch; ++i){
        chunks[i].x_start = 0;
        chunks[i].x_end = MXSIZE;

        chunks[i].y_start = (MXSIZE / noofch) * (i);
        chunks[i].y_end = (MXSIZE / noofch) * (i + 1);
    }
#ifdef FORK
    int no = 0;
    int id;
    for(int i = 0; i < noofch; ++i){
        no = i;
        id = fork();
        if(id == 0){
            break;
        }
    }

    printf("ID %d, no %d\n", id, no);
    (void)threadFunction((void *)&(chunks[no]));
    if(id > 0){
        int st = 0;
        wait(&st);
    }else{
        exit(0);
    }

#elifdef PTHREAD

	pthread_t threads[noofch];
    for(int i = 0; i < noofch; ++i){
        pthread_create(&(threads[i]), NULL, threadFunction, (void *)&(chunks[i]));
        //(void)threadFunction((void *)&(chunks[i]));
    }
    //pthread_join(threads[0], NULL);
    //pthread_join(threads[1], NULL);
    //pthread_join(threads[2], NULL);
    //pthread_join(threads[3], NULL);
    for(int i = 0; i < noofch; ++i){
        pthread_join(threads[i], NULL);
    }
    
#else
    //for(int i = 0; i < noofch; ++i){
    //    //lag::multiplyMxPartial(a, b, c, chunks[i]);
    //    (void)threadFunction((void *)&(chunks[i]));
    //}
	lag::multiplyMx(a, b, c);
#endif
}

int main(){
    printf("%s\n", NAME);

    #ifdef INTMX
        a.setIntMatrix(true);
        b.setIntMatrix(true);
        c.setIntMatrix(true);
    #endif

    c.newMatrix(MXSIZE, MXSIZE);

    a.newMatrix(MXSIZE, MXSIZE);
    a.loadTestValues();
    
    //a.setValue(0, 0, 4.0f);
    //a.setValue(1, 0, 5.0f);
    //a.setValue(2, 0, 7.0f);
    //a.setValue(0, 1, 2.0f);
    //a.setValue(1, 1, 1.0f);
    //a.setValue(2, 1, 0.0f);

    b.newMatrix(MXSIZE, MXSIZE);
    b.loadTestValues();
    //b.setValue(0, 0, 2.0f);
    //b.setValue(1, 0, 3.0f);
    //b.setValue(0, 1, 8.0f);
    //b.setValue(1, 1, 9.0f);
    //b.setValue(0, 2, 1.0f);
    //b.setValue(1, 2, 1.0f);

    //c.newMatrix(2, 2);

    clock_t tStart = clock(); // doesnt work for threads, use system time command instead
    { // Timed section
        //lag::multiplyMx(a, b, c);
    	runTest();
    }
    clock_t tStop = clock();
    double tEnd = ((double)(tStop - tStart)) / (double)CLOCKS_PER_SEC;
    tEnd *= 1000.0f; //ms
    
    #if MXSIZE < 15
    printf("MX A:\n");
    lag::prontMatrix(a);
    printf("MX B:\n");
    lag::prontMatrix(b);
    printf("MX A*B:\n");
    lag::prontMatrix(c);
    
    printf("Correct: \n");
    lag::multiplyMx(a, b, c);
    lag::prontMatrix(c);
    #endif

    //printf("Exe time = %0.3fms\n", tEnd);
    return 0;
}
