/* Disciplina: Programacao Concorrente */

#include <stdio.h>
#include <stdlib.h> 
#include <pthread.h>

long int soma = 0; 
pthread_mutex_t mutex; 
pthread_cond_t cond, imprime;
pthread_cond_t cond_start; 
int extra_pronta = 0;      

void *ExecutaTarefa(void *arg) {
  long int id = (long int) arg;
  printf("Thread : %ld esta executando...\n", id);

  
  pthread_mutex_lock(&mutex);
  while (!extra_pronta)
    pthread_cond_wait(&cond_start, &mutex);
  pthread_mutex_unlock(&mutex);

  for (int i = 0; i < 100000; i++) {
    pthread_mutex_lock(&mutex);
    soma++;
    if (soma % 1000 == 0) {
      pthread_cond_signal(&imprime);
    }
    pthread_mutex_unlock(&mutex);
  }

  printf("Thread : %ld terminou!\n", id);
  pthread_exit(NULL);
}


void *extra(void *args) {
  int nthreads = *((int*)args); 
  long int ultimo_impresso = 0;

  printf("Extra: esta executando...\n");

  pthread_mutex_lock(&mutex);
  extra_pronta = 1;
  pthread_cond_broadcast(&cond_start);
  pthread_mutex_unlock(&mutex);

  while (1) {
    pthread_mutex_lock(&mutex);

    while (soma < nthreads * 100000 && (soma % 1000 != 0 || soma == ultimo_impresso)) {
      pthread_cond_wait(&imprime, &mutex);
    }
    if (soma >= nthreads * 100000) {
      pthread_mutex_unlock(&mutex);
      break;
    }

    printf("soma = %ld\n", soma);
    ultimo_impresso = soma;
    pthread_mutex_unlock(&mutex);
  }

  printf("Extra: terminou!\n");
  pthread_exit(NULL);
}

int main(int argc, char *argv[]) {
   pthread_t *tid;
   int nthreads; 
   
   if(argc<2) {
      printf("Digite: %s <numero de threads>\n", argv[0]);
      return 1;
   }
   nthreads = atoi(argv[1]);
   int *arg_extra = malloc(sizeof(int));
   *arg_extra = nthreads;

   tid = (pthread_t*) malloc(sizeof(pthread_t)*(nthreads+1));
   if(tid==NULL) {puts("ERRO--malloc"); return 2;}

   pthread_mutex_init(&mutex, NULL);
   pthread_cond_init(&imprime, NULL);
   pthread_cond_init(&cond_start, NULL); 

   for(long int t=0; t<nthreads; t++) {
     if (pthread_create(&tid[t], NULL, ExecutaTarefa, (void *)t)) {
       printf("--ERRO: pthread_create()\n"); exit(-1);
     }
   }

   if (pthread_create(&tid[nthreads], NULL, extra,(void *) arg_extra)) {
      printf("--ERRO: pthread_create()\n"); exit(-1);
   }

   for (int t=0; t<nthreads+1; t++) {
     if (pthread_join(tid[t], NULL)) {
         printf("--ERRO: pthread_join() \n"); exit(-1); 
     } 
   } 

   free(arg_extra);            
   pthread_mutex_destroy(&mutex);
   pthread_cond_destroy(&imprime);
   pthread_cond_destroy(&cond_start); 
   free(tid);
   
   printf("Valor de 'soma' = %ld\n", soma);

   return 0;
}
