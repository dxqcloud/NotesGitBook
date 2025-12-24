#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <iostream>
using namespace std;

struct Op{         //操作
    char type;     //操作类型
    int dt;        //分数
};

int data[10000000];                             //存储线段树

void qSort(int* array,int left,int right);      //快速排序
void insert(int root,int num,int l,int r);      //插入分数
int getIndex(int root,int lh,int l,int r);      //查询分数
int search(int* num,int goal,int l,int r);      //二分查找
int slove(int n,int* num,int id,Op* op);

int main()
{
    setvbuf(stdin, new char[1 << 20], _IOFBF, 1 << 20);
    setvbuf(stdout, new char[1 << 20], _IOFBF, 1 << 20);
    memset(data,0,sizeof(int)*10000000);
    int n;
    scanf("%d",&n);
    Op* op = new Op[200000];
    int* num = new int[200001];
    int id=0;
    for(int i=0;i<n;++i){
        getchar();
        scanf("%c",&op[i].type);
        if(op[i].type=='I'){
            ++id;
            scanf("%d",&num[id]);
            op[i].dt = num[id];
        }
    }

    qSort(num,1,id);
    slove(n,num,id,op);

    return 0;
}

int slove(int n,int* num,int id,Op* op){           //求解
    int root = 1;
    for(int i=0;i<n;++i){
        if(op[i].type=='I'){                       //插入操作
            int idx = search(num,op[i].dt,1,id+1);
            insert(root,idx,1,id);
        }

        if(op[i].type=='H'){                       //找最大值
            int idx = getIndex(root,2,1,id);
            if(idx==-1){
                printf("%d\n",0);
            }else
                printf("%d\n",num[idx]);
        }

        if(op[i].type=='L'){                       //找最小值
            int idx = getIndex(root,1,1,id);
            if(idx==-1){
                printf("%d\n",0);
            }else
                printf("%d\n",num[idx]);
        }
    }
}

void insert(int root,int num,int l,int r){         //插入
    ++data[root];

    if(l==r){
        return;
    }

    int mid = (l+r)>>1;

    int lc = root<<1;
    int rc = lc+1;
    if(num>mid){                //判断进入左孩子还是右孩子
        insert(rc,num,mid+1,r);
    }else{
        insert(lc,num,l,mid);
    }
}

int getIndex(int root,int lh,int l,int r){         //查找最高分或最低分
    if(!data[root])
        return -1;

    --data[root];               //查询结束时由于需要摘除目标，故这里需要计数减1
    if(l==r){
        return l;
    }

    int mid = (l+r)>>1;
    if(lh==2){                 //查找最高分
        int lc = root<<1;      //左右孩子
        int rc = lc+1;
        if(data[rc]){
            return getIndex(rc,lh,mid+1,r);
        }
        return getIndex(lc,lh,l,mid);
    }

    if(lh==1){                 //查找最低分
        int lc = root<<1;
        int rc = lc+1;
        if(data[lc]){
            return getIndex(lc,lh,l,mid);
        }

        return getIndex(rc,lh,mid+1,r);
    }

}

int search(int* num,int goal,int l,int r){    //二分查找
    while(l < r) {
            int mid = (l + r) >> 1;           //区间中点
            if(goal < num[mid])
                r = mid;
            else
                l = mid + 1;
        }
        return --l;                           //返回不大于目标的最大下标
}


void qSort(int* array,int left,int right){    //快速排序
    if(left>=right){
        return;
    }

    int x = left;
    int y = right;
    int key = array[left];
    while(x<y){
       while(x<y && array[y] > key){
           --y;
       }

       if(x < y){
           array[x++] = array[y];
       }

       while(x<y && array[x] < key){
           ++x;
       }

       if(x < y){
           array[y--] = array[x];
       }
    }

    array[x] = key;
    qSort(array,left,x-1);
    qSort(array,x+1,right);
}

