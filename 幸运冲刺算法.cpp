#include<iostream>
#include<algorithm>
#include<cmath>
#include<ctime>
#include<cstdlib>
using namespace std;

double ans = 1, maxx = 0;
int pro = 0, fas = 0, lucky = 0;
double ch[33] = {1.0, 0.96, 0.92, 0.88, 0.84, 0.80, 0.75, 0.70, 0.65, 0.60, 0.75, 0.69, 0.63, 0.56, 0.50, 0.70, 0.64, 0.58, 0.51, 0.45, 0.67, 0.61, 0.55, 0.49, 0.43, 0.63, 0.57, 0.51, 0.46, 0.41};
int step[33], ansstep[33];

bool usd1 = false, usd2 = false, usd3 = false;
void get_ans()
{
    if (ans > (maxx + 0.0001)) {
        maxx = ans;
        for (int i = 10; i <= 20; ++i)
            ansstep[i] = step[i];
    }
}

void dfs(int deep, int waste)
{
    bool back1 = false, back2 = false, back3 = false;
    if (ans < 0.01) return;
    if (deep >= 20) {
        get_ans();
        return;
    }

    if (!usd1 && deep >= 10) {
        pro += 2;
        fas += 1;
        usd1 = true;
        back1 = true;
    }
    if (!usd2 && deep >= 15) {
        lucky += 1;
        usd2 = true;
        back2 = true;
    }
    if (!usd3 && deep >= 20) {
        pro += 2;
        fas += 1;
        usd3 = true;
        back3 = true;
    }

    double pl = ans; 

    ans *= ch[deep];
    step[deep] = 1;
    dfs(deep + 1, waste + 1);

    if (pro >= 1) {
        ans = pl * (1 - ((1 - ch[deep]) * (1 - ch[deep])));
        pro -= 1;
        step[deep] = 2;
        dfs(deep + 1, waste + 1);
        pro += 1;
    }

    if (pro >= 2) {
        ans = pl * (1 - ((1 - ch[deep]) * (1 - ch[deep]) * (1 - ch[deep])));
        pro -= 2;
        step[deep] = 5;
        dfs(deep + 1, waste + 1);
        pro += 2;
    }

    if (pro >= 3) {
        ans = pl * (1 - ((1 - ch[deep]) * (1 - ch[deep]) * (1 - ch[deep]) * (1 - ch[deep])));
        pro -= 3;
        step[deep] = 6;
        dfs(deep + 1, waste + 1);
        pro += 3;
    }

    if (pro >= 4) {
        ans = pl * (1 - ((1 - ch[deep]) * (1 - ch[deep]) * (1 - ch[deep]) * (1 - ch[deep]) * (1 - (1 - ch[deep]))));
        pro -= 4;
        step[deep] = 7;
        dfs(deep + 1, waste + 1);
        pro += 4;
    }

    if (fas >= 1) {
        fas--;
        ans = pl * ch[max(0, deep - 1)];
        step[deep] = 3;
        step[deep + 1] = 0;
        step[deep + 2] = 0;
        dfs(deep + 3, waste + 1);
        fas++;
    }

    // 使用 lucky：step = 4
    if (lucky >= 1) {
        lucky--;
        ans = pl;
        step[deep] = 4;
        step[deep + 1] = 0;
        step[deep + 2] = 0;
        dfs(deep + 3, waste + 3);
        lucky++;
    }

    // 恢复因触发技能而改变的资源
    if (back1) {
        pro -= 2;
        fas--;
        usd1 = false;
    } else if (back2) {
        lucky--;
        usd2 = false;
    } else if (back3) {
        pro -= 2;
        fas--;
        usd3 = false;
    }

    return;
}
int numb1 = 0, numb2 = 0;
bool seek1 = false, seek2 = false;
void runsp(int step, int res)
{
	if (res <= 0) 
		return ;
	if (step >= 30) {
		numb2++;
		runsp(0 , res - 1);
		return ;
	}
	if (step == 0) 
	{
		pro = 2;seek1=false;seek2=false;
	}
	if (step >= 10 && !seek1) {
		seek1 = true; pro += 2;numb1 ++;
	}
	if (step >= 20 && !seek2) {
		seek2 = true; pro += 2;numb2 ++;
	}
	double num = rand() / (double)RAND_MAX;
	if (ansstep[step] == 1) 
	{
		if(num > ch[step]) runsp(0, res-1);
		else runsp(step+1,res-1);
	} else if ((ansstep[step] == 2 || ansstep[step] == 5) && pro <= 0)  {
		if(num > ch[step]) runsp(0, res-1);
		else runsp(step+1,res-1);
	}else if ((ansstep[step] == 2 || ansstep[step] == 5) && pro > 0) {
		pro --;
		if(num > ch[step]) runsp(step, res-1);
		else runsp(step+1,res-1);
	} else if (ansstep[step] == 3) {
		if(num > ch[max(0,step-1)]) runsp(0, res-1);
		else runsp(step+3,res-1);
	} else if (ansstep[step] == 4) {
		runsp(step+3,res-3);
	} else if (ansstep[step] == 0) {
		runsp(step+1,res-1);
	} 
	return ;
}
int main()
{
	srand(time(nullptr));
    ansstep[0] = 1;
    ansstep[1] = 1;ansstep[2] = 3;ansstep[3] = 0;
    ansstep[4] = 0;ansstep[5] = 2;ansstep[6] = 2;
    ansstep[7] = 4;ansstep[8] = 0;ansstep[9] = 0;
    ans = 0.82944;
    dfs(10, 0);
    //ansstep[10] = 1;
    //ansstep[11] = 1;ansstep[12] = 1;ansstep[13] = 2;
    //ansstep[14] = 2;ansstep[15] = 3;ansstep[16] = 0;
    //ansstep[17] = 0;ansstep[18] = 4;ansstep[19] = 0;
    ansstep[20] = 0;
    ansstep[21] = 1;ansstep[22] = 1;ansstep[23] = 1;
    ansstep[24] = 1;ansstep[25] = 2;ansstep[26] = 2;
    ansstep[27] = 3;ansstep[28] = 0;ansstep[29] = 0;
    ansstep[30] = 0;
    //ansstep[27]=3;ansstep[12]=4;
    cout << "成功概率为:" << maxx*100 <<"%" << endl;
    for (int i = 0; i <= 20; ++i) {
        if (ansstep[i] != 0)
			cout << "第" << i*10 << "m : ";
        if (ansstep[i] == 1) {
        	cout <<"奔跑"<<endl;
		}
		if (ansstep[i] == 2) {
        	cout <<"防护"<<endl;
		}
		if (ansstep[i] == 3) {
        	cout <<"助跑"<<endl;
		}
		if (ansstep[i] == 4) {
        	cout <<"超级幸运"<<endl;
		}
		if (ansstep[i] == 5) {
        	cout <<"防护2次"<<endl;
		}
		if (ansstep[i] == 6) {
        	cout <<"防护3次"<<endl;
		}
    }
    int all = 30000;
    runsp(0, 30000);
    cout<< "共消耗" <<all <<"饮料"<<endl;
    cout<<"合计30分装备" << numb1 <<"件"<<endl;
    cout<<"合计32分装备" << numb2 <<"件"<<endl;
    cout<<"合计装备" << numb1 + numb2 <<"件"<<endl;
    
    return 0;
}
