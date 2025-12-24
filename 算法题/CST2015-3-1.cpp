#include <stdio.h>
#include <string.h>

#define MAX_SIZE 5000000

struct node{                 //树节点
    bool lazy;               //懒惰删除标记
    int vaule;               //区间和
};

struct interval{             //区间操作
    char type;               //操作类型 H:更新区间 Q：询问
    int left;                //区间端点
    int right;
};

node data[MAX_SIZE];         //存储树节点
interval opt[100000];        //存储操作信息

void down(int rt,int lf,int rg);                          //向下更新节点
void shift(int root,int lf,int rg,int left,int right);    //翻转
int qst(int root,int lf,int rg,int left,int right);       //询问

int main()
{
    setvbuf(stdin, new char[1 << 20], _IOFBF, 1 << 20);
    setvbuf(stdout, new char[1 << 20], _IOFBF, 1 << 20);
    memset(data,0,sizeof(node)*MAX_SIZE);

    int n,p,q;
    scanf("%d %d %d",&n,&p,&q);

    for(int i=0;i<p+q;++i){
        getchar();
        scanf("%c %d %d",&opt[i].type,
              &opt[i].left,&opt[i].right);
    }

    int root = 1;
    for(int i=0;i<p+q;++i){
        if(opt[i].type=='H'){
            shift(root,1,n,opt[i].left,opt[i].right);              //翻转区间
        }else{
            int result = qst(root,1,n,opt[i].left,opt[i].right);   //询问结果
            printf("%d\n",opt[i].right-opt[i].left+1-result);
        }
    }

    return 0;
}

void down(int rt,int lf,int rg){                      //向下更新
    if(data[rt].lazy){
        int l = rt<<1;
        int r = l+1;
        int mid = (rg+lf)>>1;
        data[l].vaule = mid-lf+1-data[l].vaule;       //更新区间和，孩子标记
        data[l].lazy = !data[l].lazy;
        data[r].vaule = rg-mid-data[r].vaule;
        data[r].lazy = !data[r].lazy;
        data[rt].lazy=false;                          //清除该节点标记
    }
}

void shift(int root,int lf,int rg,int left,int right){

    if(lf==left && rg==right){    //区间重合，返回，并反转删除标记
        data[root].vaule = right-left+1-data[root].vaule;
        data[root].lazy = !data[root].lazy;
        return;
    }

    if(lf==rg){                  //以到达叶结点，返回
        return;
    }

    int mid = (lf+rg)>>1;
    down(root,lf,rg);

    int lc = root<<1;
    int rc=lc+1;

    if(mid<left){               //根据区间关系决定反转范围
       shift(rc,mid+1,rg,left,right);
    }else if(mid>=right){
       shift(lc,lf,mid,left,right);
    }else if(mid<right && mid>=left){
        shift(lc,lf,mid,left,mid);
        shift(rc,mid+1,rg,mid+1,right);
    }
                               //更新区间和
    data[root].vaule = data[lc].vaule + data[rc].vaule;
}

int qst(int root,int lf,int rg,int left,int right){    //询问
    down(root,lf,rg);                                  //更新子节点标记

    if(lf==left && rg==right){                         //区间重合，直接返回
        return data[root].vaule;
    }

    int lc = root<<1;
    int rc=lc+1;
    int mid = (lf+rg)>>1;
    if(mid<left){                                      //根据区间关系确定搜索范围
       return qst(rc,mid+1,rg,left,right);
    }

    if(mid>=right){
       return qst(lc,lf,mid,left,right);
    }

    if(mid<right && mid>=left){
        return qst(lc,lf,mid,left,mid)+
        qst(rc,mid+1,rg,mid+1,right);
    }

}
