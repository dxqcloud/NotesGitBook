#include <stdio.h>
#include "temperature.h"

struct station{     //气象台
    int px;         //坐标
    int py;
    int tp;         //温度

    bool operator< (const station& s){    //小于重载,模板函数使用
        if(px<s.px)
            return true;
        if(px>s.px)
            return false;
        return py<s.py;
    }
};

struct Root{       //树根
    int px;        //x坐标
    int rt;        //根坐标
    bool operator >(int x){   //重载模板函数使用
        return px > x;
    }
};

struct node{       //树节点
    int left;      //左右孩子
    int right;
    long long sum; //子树总和
    int size;      //子树总和
    node():left(-1),right(-1),sum(0),size(0){}
};

node data[8000000];    //存储树节点
int index = 0;

template<class T>
void qSort(T* array,int left,int right);           //快速排序
template<class T>
int search(T* a, int goal, int left, int right);   //二分查找
long long getSum(int root,int left,int right,int y,int& size);   //获取区域和
void buildTree(int n,int& id,int* num,Root* root,station* st);   //建树
void answer(int n,int& id,int* num,Root* root,station* st);      //反馈

int main()
{
    int n = GetNumOfStation();
    station* st = new station[n+1];
    int* num = new int[n+1];
    for(int i=1;i<=n;++i){
        GetStationInfo(i-1,&st[i].px,&st[i].py,&st[i].tp);
        num[i] = st[i].py;
    }

    qSort(st,1,n);
    qSort(num,1,n);

    Root* root = new Root[n+1];    //存储个树根节点
    int id=0;
    root[id].rt=index++;
    root[id].px=-1;

    buildTree(n,id,num,root,st);   //建树
    answer(n,id,num,root,st);      //回答

    delete[] root;
    delete[] num;
    delete[] st;

    return 0;
}

void buildTree(int n,int& id,int* num,Root* root,station* st){
    for(int i=1;i<=n;++i){
        int pd;
        if(st[i].px!=st[i-1].px){         //若建立新的树，则先将前一棵树拷贝
            root[++id].px = st[i].px;
            pd = root[id-1].rt;
        }else{
            pd = root[id].rt;
        }

        root[id].rt=index++;              //新树
        int nd = root[id].rt;
        int left=1;
        int right=n;
        int y = search(num,st[i].py,1,n);
        while(left<right){                //建树
            data[nd]=data[pd];
            int mid = (left+right)>>1;

            if(y>mid){                    //新建右子树，复制左子树
                data[nd].right = index++;
                if(data[pd].right!=-1)
                    pd = data[pd].right;
                else
                    pd = data[nd].right;

                ++data[nd].size;          //更新数据
                data[nd].sum += st[i].tp;
                left = mid+1;
                nd = data[nd].right;

            }else{                        //新建左子树，复制右子树
                data[nd].left = index++;
                if(data[pd].left!=-1)
                    pd = data[pd].left;
                else
                    pd = data[nd].left;

                ++data[nd].size;
                data[nd].sum += st[i].tp;
                right = mid;
                nd = data[nd].left;
            }

        }

        data[nd] = data[pd];
        data[nd].size++;
        data[nd].sum += st[i].tp;
    }
}

void answer(int n,int& id,int* num,Root* root,station* st){
    while(1){
        int x1,y1,x2,y2;
        if(!GetQuery(&x1,&y1,&x2,&y2)){
            break;
        }

        int ix1 = search(root,x1-1,1,id);   //矩形区域对应坐标
        int iy1 = search(num,y1-1,1,n);
        int ix2 = search(root,x2,1,id);
        int iy2 = search(num,y2,1,n);

        int size=0;                         //四个区域气象站个数
        int size1=0;
        int size2=0;
        int size3=0;
        long long sum = getSum(root[ix2].rt,1,n,iy2,size);    //各个区域温度和
        long long sum1 = getSum(root[ix1].rt,1,n,iy2,size1);
        long long sum2 = getSum(root[ix2].rt,1,n,iy1,size2);
        long long sum3 = getSum(root[ix1].rt,1,n,iy1,size3);
        sum = sum-sum1-sum2+sum3;           //根据四个区域的数据，计算出矩形区域的数据
        size = size-size1-size2+size3;

        if(!size)
            Response(0);
        else{
            long long avg = sum/size;
            Response(avg);
        }
    }

}


long long getSum(int root,int left,int right,int y,int& size){
    if(root==-1 || !y ||!root)      //边界
        return 0;
    if(left==right){                //达到叶结点
        size += data[root].size;
        return data[root].sum;
    }

    int mid = (left+right)>>1;
    if(y<=mid){                     //进入左子树搜索
        return getSum(data[root].left,left,mid,y,size);
    }

    if(y>mid){                      //左子树不够，左子树+搜索右子树
        if(data[root].left!=-1){
            size += data[data[root].left].size;
            return data[data[root].left].sum +
                    getSum(data[root].right,mid+1,right,y,size);
        }
        return getSum(data[root].right,mid+1,right,y,size);
    }

}

template<class T>       //二分查找
int search(T* a, int goal, int left, int right) {
    if(!(a[right] > goal))
        return right;
    if(a[left] > goal)
        return 0;
    while(left < right) {
        int mid = (left + right) >> 1;
        if(a[mid] > goal)
            right = mid;
        else
            left = mid + 1;
    }
    return --left;
}


template<class T>      //快速排序
void qSort(T *array, int left, int right){
    if(left>=right){
        return;
    }

    int x = left;
    int y = right;
    T key = array[left];
    while(x<y){
       while(x<y && key < array[y]){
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
