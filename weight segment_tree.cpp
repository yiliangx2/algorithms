//该代码实现了一个权值线段树，支持插入、删除、查询排名、查询第k小、查询前驱、查询后继等操作，同时使用动态开点技巧。
#include <bits/stdc++.h>
using namespace std;
const int N=1e7+10,M=4e5+10;
int tr[M];
int ls[M],rs[M],tot=0;
inline void pushup(int x){
    tr[x]=tr[ls[x]]+tr[rs[x]];//动态开点后，就不能用x*2的方式存了，得开lsrs两个数组（或结构体）
}
void insert(int &x,int l,int r,int k,int p){//x是引用形式，方便传值
    if(!x) x=++tot;//动态开点
    //若p为1则插入，若p为-1则删除
    if(l==r){
        tr[x]+=p;
        return;
    }
    int mid=(l+r)/2;
    if(k<=mid) insert(ls[x],l,mid,k,p);
    else insert(rs[x],mid+1,r,k,p);
    pushup(x);
}
int kth(int x,int l,int r,int k){
    if(l==r) return l;//查到了，返回即可
    int mid=(l+r)/2;
    if(k<=tr[ls[x]]) return kth(ls[x],l,mid,k); 
    return kth(rs[x],mid+1,r,k-tr[ls[x]]);
}
int rnk(int x,int l,int r,int k){
    if(l==r) return 1;
    int mid=(l+r)/2;
    if(k<=mid) return rnk(ls[x],l,mid,k);
    return rnk(rs[x],mid+1,r,k)+tr[ls[x]];
}
int n,root;
int main(){
    cin>>n;
    while(n--){
        int opt,x;
        cin>>opt>>x;
        switch(opt){
        case 1:
            insert(root,-N,N,x,1);//因为动态开点的插入写成引用形式，所以需要带进去一个变量
            break;
        case 2:
            insert(root,-N,N,x,-1);//删除
            break;
        case 3:
            cout<<rnk(root,-N,N,x)<<endl;
            break;
        case 4:
            cout<<kth(root,-N,N,x)<<endl;
            break;
        case 5:
            cout<<kth(root,-N,N,rnk(root,-N,N,x)-1)<<endl;
            break;
        case 6:
            cout<<kth(root,-N,N,rnk(root,-N,N,x+1))<<endl;
            break;
        }
    }
}
