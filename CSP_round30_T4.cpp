#include <bits/stdc++.h>
using namespace std;
int n,m,k;
struct Road{
	int t[11][11];
	int u[2];
};
struct Node{
	int w,cnct;
	Node(){
		cnct=0;
	}
};
struct cmp{
	int operator(Node a,Node b){
		return a.cnct>b.cnct;
	}
};
Node node[1001];
bool deposit[1001];
Road road[1000000];
int stcost[2000];//station cost
vector<int> r[2001];
//priority_queue<Node,vector,cmp> de;
void roadmerge(int c){
	int r0=r[c][0],r1=r[c][1];
	int x,y;
	if(road[r0].u[0]!=c) x=0;
	else x=1;
	if(road[r1].u[0]!=c) y=0;
	else y=1;
//
    Road newr;
    newr.u[0]=road[r0].u[x];
    newr.u[1]=road[r1].u[y];
    for(int i=1;i<=k;i++){
    	for(int j=1;j<=k;j++){
    		newr.t[i][j]=INT_MAX;
    		for(int q=1;q<=k;q++){
    			if(x==0&&y==1)
    			    newr.t[i][j]=min(newr.t[i][j],stcost[c]+road[r0].t[i][k]+road[r1].t[k][j]);
    			if(x==0&&y==0)
    			    newr.t[i][j]=min(newr.t[i][j],stcost[c]+road[r0].t[i][k]+road[r1].t[j][k]);
    			if(x==1&&y==1)
    			    newr.t[i][j]=min(newr.t[i][j],stcost[c]+road[r0].t[k][i]+road[r1].t[k][j]);
    			if(x==1&&y==0)
    			    newr.t[i][j]=min(newr.t[i][j],stcost[c]+road[r0].t[k][i]+road[r1].t[j][k]);
    			//newr.t[i][j]=min(newr.t[i][j],stcost[c]+road[r0].t[i*(1^x)+k*x][i*x+k*(1^x)]+road[r1].t[][]);
			}
		}
	}
	//把newr接入，删去原来的； 
	
}
int main(){
	cin>>n>>m>>k;
	int u,v;
	for(int i=0;i<n;i++){
		cin>>stcost[i];
		node[i].w=i;
	}
	for(int i=1;i<=m;i++){
		cin>>road[i].u[0]>>road[i].u[1];
		r[road[i].u[0]].push_back(i);
		r[road[i].u[1]].push_back(i);
		node[road[i].u[0]].cnct++;
		node[road[i].u[1]].cnct++;
		for(int w=1;w<=k;w++)
		for(int j=1;j<=k;j++)
		cin>>road[i].t[w][j];
	}
	while(){
		int mn=10000,x,i=0;
		for(i=0;i<n;i++){
			if(node[i].cnct==2){
				roadmerge(i);
				break;
			}
		}
		if(i==n) break;
	}
	return 0;
}

