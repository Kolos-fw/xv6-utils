```c
#define NDIRECT   11
#define NINDIRECT (BSIZE / sizeof(uint))
#define NDINDIRECT (NINDIRECT * NINDIRECT)
#define NLINK_MAX 32767 
#define MAXFILE (NDIRECT + NINDIRECT + NDINDIRECT)

struct dinode {
  short type;              
  short major;            
  short minor;            
  short nlink;             
  uint size;               
  uint addrs[NDIRECT + 2]; 
};
```
