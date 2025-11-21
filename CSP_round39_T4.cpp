#include <bits/stdc++.h>
#include <windows.h> 
using namespace std;
//#define DEBUG
int n;
int lowbit(int x){
	return x&(-x);
}
struct Node{
	int v;
	int fa;
	int deep;
	vector<int> son,pa,cut; 
};
Node a[500010];
int find_pa(int x,int gen){
	for(int i=0;gen;i++){
		if(gen&1){
			x=a[x].pa[i];
		} 
		gen>>=1;
	}
	return x;
} 
void build_tree(int x,int deep){
	int i,j=-1;
	a[x].deep=deep;
	for(i=0;i<a[x].son.size();i++){
		if(a[x].son[i]==a[x].fa){
			j=i;
			continue;
		}
		a[a[x].son[i]].fa=x;
		build_tree(a[x].son[i],deep+1);
	}
	if(j==-1) return;
	a[x].son.erase(a[x].son.begin()+j);
	a[x].son.resize(i-1);
	
}
void pre_LCA(int x){
	int p; 
	a[x].pa.push_back(a[x].fa);
#ifdef DEBUG
    cout<<x<<" fa= "<<a[x].fa<<" deep="<<a[x].deep<<endl;
#endif 
	for(int i=1;(1<<i)<a[x].deep;i++){
		a[x].pa.push_back(a[a[x].pa[i-1]].pa[i-1]);
	}
	for(int i=0;i<a[x].son.size();i++){
		pre_LCA(a[x].son[i]);
	}
}
int LCA(int x,int y){
	if(a[x].fa==a[y].fa) return a[x].fa;
	if(a[x].deep<a[y].deep) swap(x,y);
	int i=a[x].pa.size()-1;
	while(a[x].deep>a[y].deep&&i>=0){
	    if(a[a[x].pa[i]].deep<a[y].deep){
	    	i--;
	    	continue;
		}
		x=a[x].pa[i];
		i--;	    		
	}
#ifdef DEBUG
	if(a[x].deep!=a[y].deep){
	    cout<<"wrong dx!=dy";
		exit(-3);	
	}
#endif 
    if(x==y) return x;
    if(a[x].fa==a[y].fa) return a[x].fa;
    i=a[x].pa.size()-1;
    while(i!=0){
    	if(a[x].pa[i]!=a[y].pa[i]) return LCA(a[x].pa[i],a[y].pa[i]);
    	i--;
	}
}
void pre_deal(){
	for(int i=1;i<=n;i++){
		int x=lowbit(a[i].deep),j=i;
		int fpa=find_pa(i,x);
		if(x==a[i].deep) fpa=0;
//		cout<<fpa<<endl;
//		Sleep(1000);
		while(j!=fpa){
			a[i].cut.push_back(a[j].v);
			j=a[j].fa;
//			cout<<"j="<<j<<endl;
//			Sleep(500);
		}
		sort(a[i].cut.begin(),a[i].cut.end());
		
	}
}
int full(vector<int> &in,vector<int> &out,int k){
//	cout<<"startfull"<<endl;
	int cnt=0,j,l,mid,r;
	for(int i=0;i<in.size();i++){
		j=in[i];//a[j].cut
		l=0,r=a[j].cut.size()-1;
#ifdef  DEBUG
        cout<<" infull";
        for(int u=0;u<a[j].cut.size();u++){
        	cout<<a[j].cut[u]<<" ";
		} 
		cout<<endl;
#endif
		while(l<r){
			mid=(l+r)>>1;
			if(a[j].cut[mid]<=k) l=mid+1;
			else r=mid;
		}
		if(a[j].cut[r]<=k) r++;
		//l==r;
		cnt+=r;
	}
	for(int i=0;i<out.size();i++){
		j=out[i];//a[j].cut
		l=0,r=a[j].cut.size()-1;
#ifdef DEBUG 
		cout<<" outfull";
        for(int u=0;u<a[j].cut.size();u++){
        	cout<<a[j].cut[u]<<" ";
		} 
#endif
		while(l<r){
			mid=(l+r)>>1;
			if(a[j].cut[mid]<=k) l=mid+1;
			else r=mid;
		}
		if(a[j].cut[r]<=k) r++;
		cnt-=r;
	}
	if(cnt>k+1) {
		cout<<"wrong cnt>k+1  "<<cnt<<" "<<k<<endl;
//		exit(114);
	}
	if(k+1<=cnt) return 1;
	else return 0;
}
int deal(int x,int y){
	int gp=LCA(x,y);
	int xx=x,yy=y,gg=a[gp].fa;
	vector<int> in,out;
	while(xx){
//		cout<<"xx= "<<xx<<endl;
		in.push_back(xx);
		if(lowbit(a[xx].deep)==a[xx].deep) xx=0;
		else xx=find_pa(xx,lowbit(a[xx].deep));
	}
	while(yy){
//		cout<<"yy="<<yy<<endl;
		in.push_back(yy);
		if(lowbit(a[yy].deep)==a[yy].deep) yy=0;
		else  yy=find_pa(yy,lowbit(a[yy].deep));
	}
	while(gg){
//		cout<<"gg="<<gg<<endl;
		out.push_back(gg);
		if(lowbit(a[gg].deep)==a[gg].deep) gg=0;
		else gg=find_pa(gg,lowbit(a[gg].deep));
	}
	while(gp){
//		cout<<"gp="<<gp<<endl;
		out.push_back(gp);
		if(lowbit(a[gp].deep)==a[gp].deep) gp=0;
		else gp=find_pa(gp,lowbit(a[gp].deep));
	}
	int l=0,r=n-1,mid;
	while(l<r){
		mid=(l+r)/2;
//		cout<<endl<<" mid="<<mid<<endl;
//		cout<<"whether"<<(full(in,out,mid))<<endl;
		if(full(in,out,mid)) l=mid+1;
		else r=mid;
		
	}
#ifdef DEBUG
	if(l!=r) {
		cout<<"wrong l!=r"<<endl;exit(-146);
	}
#endif
	return r;
	
	
}
int main(){
	int m,x,y;
	cin>>n>>m;
	int o,p;
	for(int i=1;i<=n;i++){
		
		a[i].v=-1;
		a[i].fa=0;
		cin>>a[i].v;
	}
	for(int i=1;i<=n-1;i++){
		cin>>o>>p;
		a[o].son.push_back(p); 
		a[p].son.push_back(o); 
	}
	build_tree(1,1);
	pre_LCA(1);
	pre_deal();
	for(int i=1;i<=m;i++){
		cin>>x>>y;
		cout<<deal(x,y)<<endl;
	}
	return 0;
}
/*
7 3
1 0 2 6 3 4 5
1 2
2 5
2 6
1 3
3 7
1 4
5 3
6 3
7 4

*/

