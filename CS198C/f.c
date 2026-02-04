#define  _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
// #include <stdio.h>

// void main(int argc, char *argv[]) {
//     printf("number of args: %d", argc);
//     for (int i = 0; i<argc; i++) {
//         printf("\n argument # %d, = %s", i, argv[i]);
//     }
// }

// int *B() {
//     int *ptr;
//     ptr = (int*) malloc(sizeof(int));
//     *ptr = 198;
//     return ptr;
// }

// int main() {
//     int *ptr = B();
//     printf("%i", *ptr);
// }

// #include <stdio.h>
// #include <stdlib.h>
// #define  INTEGER  int

// void foo(INTEGER *a) {
//     // printf("before value of a: %p \n", a);

//     a = (int *)malloc(sizeof(int));

//     // printf("after value of a: %p \n", a);

//     if (a == NULL) {
//         exit(1);
//     }

//     *a = 0;

// }


// int main() {
//     // int i = 2;
//     int *p;

//     foo(p);

//     *p = 6;
//     printf("value of p: %p \n", p);

//     printf("value of p: %d\n", *p);

//     return 0;   
// }



// int main() {

//   char *x = (char*) malloc(10);

//   char *y = NULL;

//   char *z = (char*) malloc(10);

//   size_t xsize = 10;

//   size_t ysize;

//   size_t zsize = 10;

 

//   int index = getline(&x, &xsize, stdin);

//   x[index-1] = '\0';

//   index = getdelim(&y, &ysize, ':', stdin);

//   y[index-1] = 0;

//   index = getline(&z, &zsize, stdin);

//   z[index-1] = '\0';

 

//   printf("%s%s%s", x, y, z);

//   free(x);

//   free(y);

//   free(z);

//   return 0;

// }


int main (int argc, char *argv[]) {
   char* str = argv[1]; 
   char* str2 = argv[2];
   const char ch = '5'; 
   char i = 'h';
   char *p = &i;

   printf("1st %c", p[1]);
   printf("2nd %c", *p);

  }
