```c
uint64 
sys_fblocks(void){
  struct file *f;
  struct inode *ip;
  int count = 0;
  int i, j;
  struct buf *bp, *bp2;
  uint *a, *a2;

  if (argfd(0, 0, &f) < 0) return -1;

  ip = f->ip;
  ilock(ip);

  for (i = 0; i < NDIRECT; i++) {
    if (ip->addrs[i]) {
      count++;
    }
  }

  if (ip->addrs[NDIRECT]) {
    count++;
    bp = bread(ip->dev, ip->addrs[NDIRECT]);
    a = (uint *)bp->data;
    for (j = 0; j < NINDIRECT; j++) {
      if (a[j]){
        count++;
      } 
    }
    brelse(bp);
  }

  if (ip->addrs[NDIRECT + 1]) {
    count++;
    bp = bread(ip->dev, ip->addrs[NDIRECT + 1]);
    a = (uint *)bp->data;
    for (i = 0; i < NINDIRECT; i++) {
      if (a[i] == 0)
        continue;
      bp2 = bread(ip->dev, a[i]);
      a2 = (uint *)bp2->data;
      for (j = 0; j < NINDIRECT; j++) {
        if (a2[j]){
          count++;
        }
      }
      count++;
      brelse(bp2);
    }
    brelse(bp);
  }

  iunlock(ip);
  return count;
}

uint64 
sys_bpath(void) {
  struct file *f;
  struct inode *ip;
  int n;
  uint addr;
  struct buf *bp, *bp2;
  uint *a, *a2;

  if (argfd(0, 0, &f) < 0) return -1;
  argint(1, &n);
  if (n < 0 || n >= MAXFILE) {
    printk("за пределом MAXFILE\n");
    return -1;
  }

  ip = f->ip;
  ilock(ip);

  if (n < NDIRECT) {
    addr = ip->addrs[n];
    printk("addrs[%d] -> %d\n", n, addr);
    if (addr == 0) {
        printk("  блока нет, bpath вернул -1\n");
        iunlock(ip);
        return -1;
    }
    iunlock(ip);
    return addr;
  }

  n -= NDIRECT; 
  if (n < NINDIRECT) {
    printk("addrs[%d] -> %d ", NDIRECT, ip->addrs[NDIRECT]);
    if (ip->addrs[NDIRECT] == 0) { return -1; }
    bp = bread(ip->dev, ip->addrs[NDIRECT]);
    a = (uint *)bp->data;
    addr = a[n]; 
    printk("[%d] -> %d\n", n, addr);
    brelse(bp);
    if (addr == 0) { return -1; }
    iunlock(ip);
    return addr;
  }

  n -= NINDIRECT; 
  if (n < NDINDIRECT) {
    printk("addrs[%d] -> %d ", NDIRECT + 1, ip->addrs[NDIRECT + 1]);
    if (ip->addrs[NDIRECT + 1] == 0) {
        iunlock(ip);
        return -1;
    }
    
    int idx1 = n / NINDIRECT;
    int idx2 = n % NINDIRECT;
    bp = bread(ip->dev, ip->addrs[NDIRECT + 1]);
    a = (uint *)bp->data;
    
    if (a[idx1] == 0) {
        printk("[%d] -> 0 (блока нет)\n", idx1);
        brelse(bp);
        iunlock(ip);
        return -1;
    }
    printk("[%d] -> %d ", idx1, a[idx1]);
    
    bp2 = bread(ip->dev, a[idx1]);
    a2 = (uint *)bp2->data;
    addr = a2[idx2];
    printk("[%d] -> %d\n", idx2, addr);
    
    brelse(bp2);
    brelse(bp);
    
    if (addr == 0) {
        iunlock(ip);
        return -1;
    }
    iunlock(ip);
    return addr;
  }
  iunlock(ip);
  return -1;
}
```
