#include "kernel/types.h"
#include "user/user.h"
#define NIFNIF 0
#define NUFNUF 1
#define NAFNAF 2

int
main(void)
{
    sem_init(NIFNIF, 1); 
    sem_init(NUFNUF, 0);
    sem_init(NAFNAF, 0);

    if (fork() == 0) {
        for (int i = 0; i < 5; i++) {
            sem_down(NUFNUF);
            printf("Нуф-Нуф\n");
            sem_up(NAFNAF); 
        }
    exit(0);
    }

    if (fork() == 0) {
        for (int i = 0; i < 5; i++) {
            sem_down(NAFNAF);
            printf("Наф-Наф\n");
            sem_up(NIFNIF); 
        }
        exit(0);
    }

    for (int i = 0; i < 5; i++) {
        sem_down(NIFNIF);
        printf("Ниф-Ниф\n");
        sem_up(NUFNUF); 
    }
    wait(0);
    wait(0);
    exit(0);
}
