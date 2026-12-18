```c
// Ждать события на канале cv, держа sleeplock lk.
// На время сна lk отпускается, при возврате она снова наша.
void
cv_wait(void *cv, struct sleeplock *lk)
{
sleep_prepare(cv); // записаться на канал, пока lk ещё у нас
releasesleep(lk);
sleep(); // не заснёт, если cv_broadcast уже пришёл
acquiresleep(lk);
}
// Разбудить всех, кто ждёт на канале cv.
void
cv_broadcast(void *cv)
{
wakeup(cv);
}
```
