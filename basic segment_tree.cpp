#include <bits/stdc++.h>
using namespace std;

const int N=1e6+10;
struct node{
    int sum,l,r;//线段树节点的结构体
}tr[N*4];//线段树需要开四倍空间
int a[N];

inline void pushup(int x){
    tr[x].sum=tr[x*2].sum+tr[x*2+1].sum;
}
void build(int x,int l,int r){
    tr[x].l=l,tr[x].r=r;//节点表示区间的左右界
    if(l==r){
        //若l=r，说明这个节点是叶子节点，直接赋值
        tr[x].sum=a[l];//a是原数列
        return;
    }
    int mid=(l+r)/2;//mid表示左右子区间的间隔
    build(x*2,l,mid),build(x*2+1,mid+1,r);//递归建树
    //线段树是完全二叉树，左右子节点可以用x*2,x*2+1表示
    pushup(x);//pushup操作
}
int query(int x,int l,int r){
    //区间查询
    if(tr[x].l>=l&&tr[x].r<=r) return tr[x].sum;//如果该节点的区间被要查找的区间包括了，那么就不用继续找了，直接返回改节点的值就行了
    int mid=(tr[x].l+tr[x].r)/2;
    int sum=0;
    if(l<=mid) sum+=query(x*2,l,r);//如果当前节点在要查找区间左边界的右面，那么递归查找左子树
    if(r>mid) sum+=query(x*2+1,l,r);//如果当前节点在要查找区间右边界的左面，那么递归查找右子树
    return sum;//由此得出了该区间的值，返回即可
}
void change(int now,int x,int k){
    //单点修改
    if(tr[now].l==tr[now].r){
        tr[now].sum+=k;//如果找到了该节点，那么修改它
        return;
    }
    int mid=(tr[now].l+tr[now].r)/2;
    if(x<=mid) change(now*2,x,k);//如果要寻找的节点在当前节点的左侧，就递归左子树
    else change(now*2+1,x,k);//否则递归右子树
    pushup(now);//pushup操作，维护每个节点的sum值
}

int n,q;
int main(){
    cin>>n>>q;
    for(int i=1;i<=n;i++) cin>>a[i];
    build(1,1,n);//建树
    while(q--){
        int t,b,c;
        cin>>t>>b>>c;
        if(t==1) change(1,b,c);
        else cout<<query(1,b,c)<<endl;
    }
}
