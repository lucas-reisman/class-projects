#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#include <stdbool.h>
#include <errno.h>

int enthusiasts_done = 0; // number of enthusiasts that finished their recipes
int finishing = 0; // sets to 1 when the treads are ready to exit
int global_track = 0; // keeps track of current running enthusiast

void *supply(void*);
void *demand(void*);
void names(int);

#define NUM_THREADS 27
int ingre[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
/*
   0 = white tea leaf
   1 = green tea leaf
   2 = oolong tea leaf
   3 = chamomile
   4 = peppermint oil
   5 = hibiscus tea leaf
   6 = puffed rice
   7 = spice
   8 = dried berries
   
   0, 1, 2, and 5 are the tea leaves
*/

//sem_t mutex;
sem_t sup[9];
sem_t enthu[18];
sem_t parent;

int main() {
	printf("CS 370 Project 5 - Tea Enthusiast Problem - Solved by Lucas Reisman\n\n");
	
	pthread_t thread[NUM_THREADS];
	pthread_attr_t thread_attr;
	pthread_attr_init(&thread_attr);
	
	sem_init(&parent, 0, 0);
	
	int tid = 0;
	
	for (; tid < NUM_THREADS/3; tid++) { // create supplier threads
		sem_init(&sup[tid], 0, 0); // initialize the corresponding sem
		
		printf("Supplier of ");
		names(tid);
		printf(" initialized with 4 pouches\n");
		
		ingre[tid] = 4;
		global_track = tid;
		if (pthread_create(&thread[tid], &thread_attr, supply, &tid)) {
			printf("Error creating thread %d\n", tid);
			exit(-1);
		}
		sem_wait(&parent); // locks parent until the thread creation is complete
	}
	printf("\n");
	
	global_track = 0;
	for (; tid < NUM_THREADS; tid++) { // create enthusiast threads
		sem_init(&enthu[global_track], 0, 0); // initialize the corresponding sem
		if (pthread_create(&thread[tid], &thread_attr, demand, &tid)) {
			printf("Error creating thread %d\n", tid);
			exit(-1);
		}
		sem_wait(&parent); // locks parent until the thread creation is complete
		global_track = global_track + 1;
	}
	global_track = 0;
	
	sem_post(&enthu[0]);
	sem_wait(&parent); // sleeps until it's time to rotate the enthusiasts
	
	for (tid = 0; tid < NUM_THREADS; tid++) { // join the threads
		if (pthread_join(thread[tid], NULL)) {
			printf("Error joining thread %d\n", tid);
		}
	}
	
	return 0;
}

void *supply(void* args) {
	int stock = 0;
	int supplier = global_track;
	
	sem_post(&parent);
	sem_wait(&sup[supplier]);
	
	do { //critical section
		if (enthusiasts_done >= 18 || finishing != 0) { break; }
		
		stock = rand() % 10;
		stock = stock + 1; // ensures stock isn't 0
		
		printf("\x1b[34mSupplier of ");
		names(supplier);
		printf(" woke up to restock\n");
		if (stock == 1) {
			printf("\x1b[31mSupplier added %d ", stock);
			names(supplier);
			printf(" pouch to the table\033[0m\n");
		} else {
			printf("\x1b[31mSupplier added %d ", stock);
			names(supplier);
			printf(" pouches to the table\033[0m\n"); }
		
		ingre[supplier] = stock;
		// end of critical section
		
		sem_post(&enthu[global_track]); // wakes up the current enthusiast
		sem_wait(&sup[supplier]);
	} while(enthusiasts_done < 18 && finishing == 0);
	
	pthread_exit(args);
}

void *demand(void* args) {
	int enthusiast = global_track;
	int recipe[9];
	int count = 1;
	
	int drinks = rand() % 6;
	drinks = drinks + 15;
	
	int num = enthusiast + 1;
	sem_post(&parent);
	do {
		sem_wait(&enthu[enthusiast]);
		if (count == drinks) { break; }
		
		// start of critical section
		while (true) { // generate the leaves for the current recipe
			recipe[0] = rand() % 2;
			recipe[1] = rand() % 2;
			recipe[2] = rand() % 2;
			recipe[5] = rand() % 2;
			if (recipe[0] == 1 || recipe[1] == 1 || recipe[2] == 1 || recipe[5] == 1) { break; } // must have at least one tea leaf
		}
		while (true) { // generate the other ingredients for the current recipe
			recipe[3] = rand() % 2;
			recipe[4] = rand() % 2;
			recipe[6] = rand() % 2;
			recipe[7] = rand() % 2;
			recipe[8] = rand() % 2;
			if (recipe[3] == 1 || recipe[4] == 1 || recipe[6] == 1 || recipe[7] == 1 || recipe[8] == 1) { break; } // must have at least one other ingredient
		}
		
		printf("Enthusiast %d recipe %d/%d: ", num, count, drinks);
		int prepare = 0;
		int listCheck = 0;
		for (; prepare < 9; prepare++) {
			if (recipe[prepare] == 1) {
				if (listCheck > 0) { printf(", "); }
				names(prepare);
				listCheck = listCheck + 1;
			}
		}
		printf("\n");
		
		for (prepare = 0; prepare < 9; prepare++) {
			if (recipe[prepare] == 1) {
				if (ingre[prepare] < 1) { // if there's a shortage, wake up the corresponding supplier
					global_track = enthusiast;
					sem_post(&sup[prepare]);
					sem_wait(&enthu[enthusiast]);
				}
				ingre[prepare] = ingre[prepare] - 1;
				printf("\x1b[33mEnthusiast %d took ", num); // should be yellow
				names(prepare);
				printf(" (%d left)\033[0m\n", ingre[prepare]); // should be yellow
			}
		}
		
		printf("\x1b[32mEnthusiast %d prepared tea\033[0m\n", num); // should be green
		count = count + 1;
		// end of critical section
		
		if (num == 18) {
			sem_post(&enthu[0]);
		} else { sem_post(&enthu[num]); }
	} while (count <= drinks);
	
	//finishing:
	
	enthusiasts_done = enthusiasts_done + 1;
	
	while (enthusiasts_done < 18) {
		if (enthusiasts_done >= 18) { break; }
		sem_wait(&enthu[enthusiast]);
		
		if (num == 18) {
			sem_post(&enthu[0]);
		} else { sem_post(&enthu[num]); }
	}
	
	if (enthusiasts_done == 18) {
		finishing = 1;
		for (int i = 0; i < 9; i++) {
			sem_post(&sup[i]);
		}
		for (int j = 0; j < 18; j++) {
			if (j != enthusiast) { sem_post(&enthu[j]); }
		}
	}
	
	sem_post(&parent);
	pthread_exit(args);
}

void names(int iType) {
	switch(iType) {
		case 0: printf("white tea leaf");
			break;
		case 1: printf("green tea leaf");
			break;
		case 2: printf("oolong");
			break;
		case 3: printf("chamomile");
			break;
		case 4: printf("peppermint oil");
			break;
		case 5: printf("hibiscus");
			break;
		case 6: printf("puffed rice");
			break;
		case 7: printf("spice");
			break;
		case 8: printf("dried berries");
			break;
	}
	return;
}
