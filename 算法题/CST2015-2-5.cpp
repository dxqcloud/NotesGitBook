#include <stdio.h>

struct target{
    int l;
    int r;
    int w;
};

struct shot{
    int x;
    int a;
    int b;
    int c;
};

struct Node{
    int l;         //左子树坐标
    int r;         //右子树坐标
    int size;      //子树规模
    long long sum;       //子树抗性之和
    Node():l(-1),r(-1),size(0),sum(0){}

};

Node tree[10000000];
int index = 0;

void qSortl(target* array,int left,int right);
void qSortr(target* array,int left,int right);
void toStr(int d,char* s);
long long getSum(int,int);
void dfs(int);

int main()
{

    setvbuf(stdin, new char[1 << 20], _IOFBF, 1 << 20);
    setvbuf(stdout, new char[1 << 20], _IOFBF, 1 << 20);
    int m,n;

    scanf("%d %d",&m,&n);

    target* tar = new target[m];
    target* tar1 = new target[m];
    shot* sh = new shot[n];

    for(int i=0;i<m;++i){
        scanf("%d %d %d",&tar[i].l,
              &tar[i].r,&tar[i].w);
    }

    for(int i=0;i<n;++i){
        scanf("%d %d %d %d",&sh[i].x,&sh[i].a,
              &sh[i].b,&sh[i].c);
    }

    for(int i=0;i<m;++i){
        tar1[i] = tar[i];
    }

    qSortl(tar,0,m-1);             //按左区间排序
    qSortr(tar1,0,m-1);            //按右区间排序
    //printf("\n");

//    for(int i=0;i<m;++i){
//        printf("%d %d %d\n",tar[i].l,
//              tar[i].r,tar[i].w);
//    }

//    printf("\n");

//    for(int i=0;i<m;++i){
//        printf("%d %d %d\n",tar1[i].l,
//              tar1[i].r,tar1[i].w);
//    }

//    printf("\n");

    int l=0;
    int r=0;
    int* root = new int[n+1];
    root[1] = index++;              //第一个节点坐标

    while(l<m && tar[l].l==1){       //添加节点
        int id = root[1];            //第一棵树坐标
        int w = tar[l].w;            //权值
        char s[26];
        toStr(w,s);
       // printf("%s\n",s);
        for(int i=0;i<24;++i){
            tree[id].sum += w;
            tree[id].size++;

            if(s[i]=='0'){                      //插入左边
                if(tree[id].l==-1){             //左边没有子树
                    tree[id].l = index++;       //新建左节点
                }

                id = tree[id].l;
            }

            else{
                if(tree[id].r==-1){             //右边没有子树
                    tree[id].r = index++;       //新建节点
                }

                id = tree[id].r;
            }
        }

        tree[id].size++;
        tree[id].sum += w;
        l++;
    }

    for(int i=2;i<=n;++i){

        int f = 1;                       //第一次插入
        root[i] = index++;               //新建新节点
        tree[root[i]] = tree[root[i-1]];
        while(l<m && tar[l].l==i){       //添加节点

            Node pd;                      //前一棵树的节点
//            //if(f==1)
//                pd = tree[root[i-1]];
//            else
                pd = tree[root[i]];
            int id = root[i];            //本树节点
            char s[26];
            int w = tar[l].w;
            toStr(w,s);
           // printf("insert %d for %d\n",w,i);
            for(int j=0;j<24;++j){
                tree[id] = pd;
                if(s[j]=='0'){                    //添加到左子树,复制右子树
                    tree[id].l = index++;
                    if(pd.l!=-1)
                        pd = tree[pd.l];
                    else
                        pd = tree[tree[id].l];

                    tree[id].sum += w;
                    tree[id].size++;
                    id = tree[id].l;


                }

                else{                              //添加到右子树,复制左子树

                    tree[id].r = index++;
                    if(pd.r!=-1)
                        pd = tree[pd.r];
                    else
                        pd = tree[tree[id].r];

                    tree[id].sum += w;
                    tree[id].size++;
                    id = tree[id].r;
                }

                //printf("pd:%d\n",pd);
            }

            tree[id] = pd;
            tree[id].size++;
            tree[id].sum += w;
            f++;
            l++;
        }

        while(r<m && tar1[r].r==i-1){               //删除节点
            Node pd;                      //前一棵树的节点

//            if(f==1)
//                pd = tree[root[i-1]];
//            else
                pd = tree[root[i]];

            int id = root[i];
            char s[26];
            int w = tar1[r].w;
           // printf("del %d for %d\n",w,i);

            toStr(w,s);
            //printf("del w:%d %s\n",w,s);
            for(int j=0;j<24;++j){

                tree[id] = pd;

               // printf("%d %d %d %d\n",pd.l,pd.r,pd.size,pd.sum);
                if(s[j]=='0'){                    //删除到左子树,复制右子树



                    //if(pd.l!=-1)
                        pd = tree[pd.l];
//                    else
//                        pd = tree[tree[id].l];
//                    if(pd.size==1){
//                        tree[id].l = -1;
//                        tree[id].sum -= w;
//                        tree[id].size--;
//                        break;
//                    }

                    tree[id].l = index++;

                    //printf("size:%d sum%d    ",tree[id].size,tree[id].sum);
                    tree[id].sum -= w;
                    tree[id].size--;
                    //printf("size:%d sum%d\n\n",tree[id].size,tree[id].sum);
                    id = tree[id].l;

                }

                else{                              //添加到右子树,复制左子树
                    tree[id].r = index++;
                   // if(pd.r!=-1)
                        pd = tree[pd.r];
//                    else
//                        pd = tree[tree[id].r];

//                    if(pd.size==1){
//                        tree[id].r = -1;
//                        tree[id].sum -= w;
//                        tree[id].size--;
//                        break;
//                    }

                   // printf("size:%d sum:%d ",tree[id].size,tree[id].sum);
                    tree[id].sum -= w;
                    tree[id].size--;
                    //printf("size:%d sum:%d\n\n",tree[id].size,tree[id].sum);
                    id = tree[id].r;
                }


            }

           // printf("id:%d\n",tree[id].l);
//            if(s[23]=='0'){                    //删除到左子树,复制右子树
//                tree[id] = pd;
//                tree[id].l = -1;

//               // printf("size:%d sum%d    ",tree[id].size,tree[id].sum);
//                tree[id].sum -= w;
//                //tree[id].size--;
//                //printf("size:%d sum%d\n\n",tree[id].size,tree[id].sum);


//            }

//            else{                              //添加到右子树,复制左子树
//                tree[id] = pd;
//                tree[id].r = -1;
//                //printf("size:%d sum:%d ",tree[id].size,tree[id].sum);
//                tree[id].sum -= w;
//                tree[id].size--;
//                //printf("size:%d sum:%d\n\n",tree[id].size,tree[id].sum);
//            }


//            tree[id].sum -= w;
//            tree[id].size--;
            tree[id] = pd;
            tree[id].size--;
            tree[id].sum -= w;
            r++;
        }
    }




    long long pre = 1;
    for(int i=0;i<n;++i){
        int ki = (sh[i].a*pre+sh[i].b)%sh[i].c+1;
        //printf("ki: %d\n",ki);
        long long g = getSum(root[sh[i].x],ki);
        pre = g;

        printf("%lld\n",g);
//        printf("K:%d:\n",sh[i].x);
//        dfs(root[sh[i].x]);
//        printf("\n");
    }


    //printf("%d\n",tree[tree[root[1]].l].sum);
    //printf("\nEND!\n");
    return 0;
}

void dfs(int i){
    if(i==-1)
        return;
    if(tree[i].l==-1 && tree[i].r == -1){
        printf("size:%d %d \n",tree[i].size,tree[i].sum);
    }

    else{
        dfs(tree[i].l);
        dfs(tree[i].r);
    }
}

long long getSum(int id, int k){
    if(id==-1 || k==0)
        return 0;
    if(tree[id].l==-1){
        if(tree[id].r==-1){
            if(tree[id].size>0)
                return k*tree[id].sum/tree[id].size;

        }
        return getSum(tree[id].r,k);
    }

    if(tree[tree[id].l].size<=k){
        return tree[tree[id].l].sum + getSum(tree[id].r,k-tree[tree[id].l].size);
    }

    else{
        return getSum(tree[id].l,k);
    }
}

void toStr(int d,char* s){
    // s = new char[30];    //include '\0'

     int i;
     for(i=0;i<24;i++)
     {
         int n = d & (1<<(23-i));
         n = n >> (23-i);
         s[i] = (n == 0) ? '0' : '1';
     }
     s[i] = '\0';

}

void qSortl(target* array,int left,int right){    //快速排序
    if(left>=right){
        return;
    }

    int x = left;
    int y = right;
    target key = array[left];
    while(x<y){
       while(x<y && array[y].l > key.l){
           --y;
       }

       if(x < y){
           array[x++] = array[y];
       }

       while(x<y && array[x].l < key.l){
           ++x;
       }

       if(x < y){
           array[y--] = array[x];
       }
    }

    array[x] = key;
    qSortl(array,left,x-1);
    qSortl(array,x+1,right);

}

void qSortr(target* array,int left,int right){    //快速排序
    if(left>=right){
        return;
    }

    int x = left;
    int y = right;
    target key = array[left];
    while(x<y){
       while(x<y && array[y].r > key.r){
           --y;
       }

       if(x < y){
           array[x++] = array[y];
       }

       while(x<y && array[x].r < key.r){
           ++x;
       }

       if(x < y){
           array[y--] = array[x];
       }
    }

    array[x] = key;
    qSortr(array,left,x-1);
    qSortr(array,x+1,right);
}


//for(int i=0;i<m;++i){
//    printf("%d %d %d\n",tar[i].l,
//          tar[i].r,tar[i].w);
//}

//printf("\n");

//for(int i=0;i<m;++i){
//    printf("%d %d %d\n",tar1[i].l,
//          tar1[i].r,tar1[i].w);
//}
