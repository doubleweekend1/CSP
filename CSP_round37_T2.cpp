#include <bits/stdc++.h>
using namespace std;
int n,m,a[101];
int dp[10001];//dp[i]=when eat i apple ,the value; 
int main(){
	cin>>n>>m;
	for(int i=1;i<=m;i++){
		cin>>a[i];
	}
	for(int i=1;i<=m;i++){
		for(int j=i;j<=n;j++){
			dp[j]=max(dp[j],dp[j-i]+a[i]);
		}
	}
	cout<<dp[n];
	return 0;
}

