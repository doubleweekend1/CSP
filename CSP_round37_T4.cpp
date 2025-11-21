#include <bits/stdc++.h>
using namespace std;
const int mod=998244353;
int g[100001],a[100001];
long long ans,cnt;
int gcd(int x,int y){
	if(x==0) return y;
	return gcd(y%x,x);
}
struct Duan{
	int l,r,v;
	long long count(){
		long long c;
		c=(l+r);
		c=c*(r-l+1)/2;
		c=c*v;
		c=c%mod;
		return c;
	}
};
Duan d[100001];
int n,p=1;
int main(){
	cin>>n;
	for(int i=1;i<=n;i++){
		cin>>a[i];
	}
//	d[1].v=a[n]; 
//	d[1].r=d[1].l=n;
    p=0;
	for(int i=n;i>=1;i--){
		++p;
		d[p].l=d[p].r=i;
		d[p].v=a[i];
		for(int j=1;j<=p;j++){
			d[j].v=gcd(d[j].v,a[i]);
			ans+=i*d[j].count();
			ans=ans%mod;
		}
		int k=1;
		for(int j=1;j<=p;j++){
			if(d[j].v==d[k].v){
				d[k].l=d[j].l;
			}
			else{
				++k;
				d[k]=d[j];
			}			
		}
		p=k;
    	
		
	}
	cout<<ans;
	
	
	
	
	
	
	
	
	
	return 0;
}

