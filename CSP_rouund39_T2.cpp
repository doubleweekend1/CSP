#include <bits/stdc++.h>
using namespace std;
int n,L,s; 
struct Spot{
	int x,y;
};
Spot white[29],black[16];
struct Section{
	int l,r;
};
Section sec[40001];
int a[201][201];
int flag[40001];
void be(){
	white[0]={0,0};
	white[1]={0,1};
	white[2]={0,2};
	white[3]={0,3};
	white[4]={0,4};
	white[5]={0,5};
	white[6]={0,6};
	white[7]={0,7};
	white[8]={0,8};
	white[9]={1,0};
	white[10]={1,3};
	white[11]={1,6};
	white[12]={1,8};
	white[13]={2,3};
	white[14]={2,4};
	white[15]={2,5};
	white[16]={2,6};
	white[17]={2,7};
	white[18]={2,0};
	white[19]={3,0};
	white[20]={3,5};
	white[21]={3,6};
	white[22]={4,0};
	white[23]={4,1};
	white[24]={4,2};
	white[25]={4,3};
	white[26]={4,4};
	white[27]={4,5};
	white[28]={4,6};
	black[0]={1,1};
	black[1]={1,2};
	black[2]={1,4};
	black[3]={1,5};
	black[4]={1,7};
	black[5]={2,1};
	black[6]={2,2};
	black[7]={2,8};
	black[8]={3,1};
	black[9]={3,2};
	black[10]={3,3};
	black[11]={3,4};
	black[12]={3,7};
	black[13]={3,8};
	black[14]={4,7};
	black[15]={4,8};
}
void count(int x,int y){//k<=mn   k>mx
	int mn=L+2;
	for(int i=0;i<29;i++){
		mn=min(mn,a[x+white[i].x][y+white[i].y]);
	}
	int mx=-1;
	for(int i=0;i<16;i++){
		mx=max(mx,a[x+black[i].x][y+black[i].y]);
	}
//	cout<<x<<" "<<y<<" "<<mx<<" "<<mn<<" "<<s<<endl;
	if(mn<=mx) return ;
	sec[s].l=mx+1;
	sec[s].r=mn;
	s++;
//	cout<<x<<" "<<y<<" "<<mx<<" "<<mn<<" "<<s<<endl;
	return ;
}
bool cmp(Section aa,Section bb){
	return (aa.l<bb.l);
}
bool operator<(Section aa,Section bb){
	return aa.l<bb.l;
}
int main(){
	be();
//	cout<<white[1].x<<" "<<white[1].y;
	cin>>n>>L;
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			cin>>a[i][j];
		}
	}
	for(int i=0;i<=n-5;i++){
		for(int j=0;j<=n-9;j++){
			count(i,j);
		}
	}

//	cout<<"s="<<s<<endl;
//	assert(s >= 0 && "s不能为负数！");
	sort(sec,sec+s);
//	cout<<"health"<<endl;
	int l=0,r=-1;
	for(int i=0;i<s;i++){
		if(sec[i].l<=r) {
			r=max(sec[i].r,r);
		}
		else{
			for(int j=l;j<=r;j++){
		        flag[j]=1;
	        }
			l=sec[i].l;
			r=sec[i].r;
		}
	}
	for(int j=l;j<=r;j++){
		flag[j]=1;
	}
	for(int i=0;i<L;i++){
		if(flag[i]) cout<<i<<endl;
	}
	return 0;
}

