#include<bits/stdc++.h>
#include<algorithm>
using namespace std;
//https://www.codingninjas.com/studio/problems/the-n-queens-puzzle_981286?topList=love-babbar-dsa-sheet-problems&leftPanelTab=0
bool issafe(int x, int y, vector<vector<int>>& chess){
	if(chess[x][y] >= 0) return true;
	return false;
}
void solve(int col, int n, vector<vector<int>>& ans, vector<vector<int>>& chess){
	if(col==n){
		vector<int> v;
		for(int i=0; i<n; i++){
			for(int j=0; j<n; j++){
				if(chess[i][j] < 0) v.push_back(0);
				else v.push_back(chess[i][j]);
			}
		}
		ans.push_back(v);
		v.clear();
		return;
	}
	for(int i=0; i<n; i++){
		if(issafe(i, col, chess)){
			for(int j=0; j<n; j++){
				if(chess[j][col] >= 0) chess[j][col]=(-1*col);
			}
			for(int j=0; j<n; j++){
				if(chess[i][j] >= 0) chess[i][j]=(-1*col);
			}
			for(int j=-n; j<=n; j++){
				if(((i-j >= 0) and (i-j < n)) and ((col-j >= 0) and (col-j < n))){
					if(chess[i-j][col-j] >= 0) chess[i-j][col-j]=(-1*col);
				}
			}
			for(int j=-n; j<=n; j++){
				if(((i+j >= 0) and (i+j < n)) and ((col-j >= 0) and (col-j < n))){
					if(chess[i+j][col-j] >= 0) chess[i+j][col-j]=(-1*col);
				}
			}
			chess[i][col]=1;
			solve(col+1,n,ans,chess);
			for(int j=0; j<n; j++){
				if(chess[j][col]==(-1*col)) chess[j][col]=0;
			}
			for(int j=0; j<n; j++){
				if(chess[i][j]=(-1*col)) chess[i][j]=0;
			}
			for(int j=-n; j<=n; j++){
				if(((i-j >= 0) and (i-j < n)) and ((col-j >= 0) and (col-j < n))){
					if(chess[i-j][col-j]==(-1*col)) chess[i-j][col-j]=0;
				}
			}
			for(int j=-n; j<=n; j++){
				if(((i+j >= 0) and (i+j < n)) and ((col-j >= 0) and (col-j < n))){
					if(chess[i+j][col-j]==(-1*col)) chess[i+j][col-j]=0;
				}
			}
		}
	}
}
vector<vector<int>> nQueens(int n){
	vector<vector<int>> ans;
	if(n==1 || n==2 || n==3) return ans;
	vector<vector<int>> chess(n, vector<int>(n, 0));
	solve(0,n,ans,chess);
	return ans;
} //logically correct solution acc. to me, but gave wrong output

bool isSafe(int n, int row, int col, vector<vector<int>>& chess){
	for(int y=col-1; y>=0; y--){
		if(chess[row][y]==1) return false;
	}
	int x=row-1, y=col-1;
	while(x>=0 and y>=0){
		if(chess[x][y]==1) return false;
		x--;
		y--;
	}
	x=row+1;
	y=col-1;
	while(x<n and y>=0){
		if(chess[x][y]==1) return false;
		x++;
		y--;
	}
	return true;
}
void solve(int col, int n, vector<vector<int>>& ans, vector<vector<int>>& chess){
	if(col==n){
		vector<int> v;
		for(int i=0; i<n; i++){
			for(int j=0; j<n; j++){
				v.push_back(chess[i][j]);
			}
		}
		ans.push_back(v);
		v.clear();
		return;
	}
	for(int row=0; row<n; row++){
		if(isSafe(n, row, col, chess)){
			chess[row][col]=1;
			solve(col+1, n, ans, chess);
			chess[row][col]=0;
		}
	}
}
vector<vector<int>> nQueens(int n){
	vector<vector<int>> ans;
	if(n==2 || n==3) return ans;
	vector<vector<int>> chess(n, vector<int>(n, 0));
	solve(0,n,ans,chess);
	return ans;
} //solution provided in video. Very simple and intuitive


bool isSafe(int n, int row, int col, vector<vector<int>>& chess, unordered_map<int, int>& m1, unordered_map<int, int>& m2, unordered_map<int, int>& m3){
	if(m1[row]==1) return false;
	if(m3[row-col]==1) return false;
	if(m2[row+col]==1) return false;
	return true;
}
void solve(int col, int n, vector<vector<int>>& ans, vector<vector<int>>& chess, unordered_map<int, int>& m1, unordered_map<int, int>& m2, unordered_map<int, int>& m3){
	if(col==n){
		vector<int> v;
		for(int i=0; i<n; i++){
			for(int j=0; j<n; j++){
				v.push_back(chess[i][j]);
			}
		}
		ans.push_back(v);
		v.clear();
		return;
	}
	for(int row=0; row<n; row++){
		if(isSafe(n, row, col, chess, m1, m2, m3)){
			chess[row][col]=1;
			m1[row]=1;
			m2[row+col]=1;
			m3[row-col]=1;
			solve(col+1, n, ans, chess, m1, m2, m3);
			chess[row][col]=0;
			m1[row]=0;
			m2[row+col]=0;
			m3[row-col]=0;
		}
	}
}
vector<vector<int>> nQueens(int n){
	vector<vector<int>> ans;
	if(n==2 || n==3) return ans;
	vector<vector<int>> chess(n, vector<int>(n, 0));
	unordered_map<int, int> m1; //to imptove TC from O(N) to O(1) of row-search in isSafe func.
	unordered_map<int, int> m2; //to imptove TC from O(N) to O(1) of lower-diagonal search in isSafe func.
	unordered_map<int, int> m3; //to imptove TC from O(N) to O(1) of upper-diagonal search in isSafe func.
	solve(0,n,ans,chess,m1,m2,m3);
	return ans;
} //optimized algo(TC improves slightly, but not much)
//TC of both the above algo: O(N!) ans SC of both above algo: O(N*N)


using namespace std;
#define ll long long
#define ull unsigned long long int
#define mod 1000000007
#define f(a,b,c) for(int i=a; i<b; i+=c)
#define mini(v) *min_element(v.begin(), v.end())
#define maxi(v) *max_element(v.begin(), v.end())
#define a(v) accumulate(v.begin(), v.end(), 0)
#define r(v) reverse(v.begin(), v.end())
#define bs(v,z) binary_search(v.begin(), v.end(), z)
#define c(v,p) count(v.begin(), v.end(), p)
#define pi pair<int, int>
#define di deque<int>
#define dl deque<long long>
#define mi map<int, int>
#define ui unordered_map<int, int>
#define vi vector<int> 
#define vl vector<long long>
#define vc vector<char> 
#define vb vector<bool> 
#define vvi vector<vector<int>>
#define FIO ios_base::sync_with_stdio(0);cin.tie(0);cout.tie(0)
#define mp make_pair
#define s(v) sort(v.begin(), v.end())
#define fr front()
#define bk back()
#define pf push_front
#define pb push_back
#define pqmax priority_queue<int>
#define pqmin priority_queue<int, vector<int>, greater<int>>
#define e endl

void do_row_zero(int n, vvi& chess, int row, int col){
	f(col+1, n, 1){
		if(chess[row][i] != -1) chess[row][i]++;
	}
	f(0, col, 1){
		if(chess[row][i] != -1) chess[row][i]++;
	}
}
void do_col_zero(int n, vvi& chess, int row, int col){
	f(row+1, n, 1){
		if(chess[i][col] != -1) chess[i][col]++;
	}
	f(0, row, 1){
		if(chess[i][col] != -1) chess[i][col]++;
	}
}
void do_pdia_zero(int n, vvi& chess, int row, int col){
	int c = col + 1, r = row - 1;
	while(c < n and r >= 0){
		if(chess[r][c] != -1) chess[r][c]++;
		r--; c++;
	}
	r = row + 1;
	c = col - 1;
	while(c >= 0 and r < n){
		if(chess[r][c] != -1) chess[r][c]++;
		r++; c--;
	}
}
void do_adia_zero(int n, vvi& chess, int row, int col){
	int c = col + 1, r = row + 1;
	while(c < n and r < n){
		if(chess[r][c] != -1) chess[r][c]++;
		r++; c++;
	}
	r = row - 1;
	c = col - 1;
	while(c >= 0 and r >= 0){
		if(chess[r][c] != -1) chess[r][c]++;
		r--; c--;
	}
}
void solve(int n, vvi& chess, vvi& ans, int rank){
	if(rank == n) return;
	vi v;
	vvi reference = chess;
	f(0, n, 1){
		if(chess[rank][i] == 0){
			chess[rank][i] = -1;
			if(rank == n-1){
				f(0, n, 1){
					for(int j=0; j<n; j++){
						if(chess[i][j] == -1) v.pb(1);
						else v.pb(0);
					}
				}
				ans.pb(v);
				v.clear();
			}
			do_row_zero(n, chess, rank, i);
			do_col_zero(n, chess, rank, i);
			do_pdia_zero(n, chess, rank, i);
			do_adia_zero(n, chess, rank, i);
			solve(n, chess, ans, rank+1);
			chess = reference;
		}
	}
}
vector<vector<int>> nQueens(int n){
	vvi ans;
	vvi chess(n, vi(n, 0));
	solve(n, chess, ans, 0);
	return ans;
} //solution written by me, and better than 7% TC.

int main(){
    return 0;
}