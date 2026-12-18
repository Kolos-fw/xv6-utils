#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "spinlock.h"
#include "sleeplock.h"
#define NSEM 16
struct sem {
struct sleeplock lk; // защищает count
int count;
} sems[NSEM];
void
seminit(void)
{
for (int i = 0; i < NSEM; i++)
initsleeplock(&sems[i].lk, "sem");
}
// Семафор по номеру из аргумента n системного вызова.
static struct sem *
argsem(int n)
{
int id;
argint(n, &id);
if (id < 0 || id >= NSEM)
return 0;
return &sems[id];
}

uint64
sys_sem_init(void)
{
    struct sem *s = argsem(0);
    int value;
    argint(1, &value);
    if (s == 0 || value < 0)
        return -1;
    acquiresleep(&s->lk);
    s->count = value;
    releasesleep(&s->lk);
    return 0;
}

uint64
sys_sem_down(void)
{
    struct sem *s = argsem(0);
    if (s == 0)
        return -1;
    acquiresleep(&s->lk);
    while (s->count == 0)
        cv_wait(&s->count, &s->lk);
    s->count--;
    releasesleep(&s->lk);
    return 0;
}
uint64
sys_sem_up(void)
{
    struct sem *s = argsem(0);
    if (s == 0)
        return -1;
    acquiresleep(&s->lk);
    s->count++;
    cv_broadcast(&s->count);
    releasesleep(&s->lk);
    return 0;
}
