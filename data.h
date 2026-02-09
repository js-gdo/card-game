#pragma once
#include<vector>
#include<string>
#include<Windows.h>
#include<ctime>
#include<fstream>
using namespace std;
#define GREEN FOREGROUND_GREEN
#define BLUE FOREGROUND_BLUE
#define RED FOREGROUND_RED
#define YELLOW FOREGROUND_RED|FOREGROUND_GREEN
#define PURPLE FOREGROUND_RED|FOREGROUND_BLUE
#define WHITE FOREGROUND_RED|FOREGROUND_GREEN|FOREGROUND_BLUE
struct card {
    WORD color;//卡牌颜色(即等级)
    string Name;//卡牌名称
    int money;//卡牌价格
};
//卡牌数据
vector<card> c_white = {
    {WHITE,"火焰I     ",10},
    {WHITE,"水晶I     ",12},
    {WHITE,"风暴I     ",14},
    {WHITE,"大地I     ",16}
};
vector<card> c_green = {
    {GREEN,"黑曜石I   ",25},
    {GREEN,"翡翠I     ",30},
    {GREEN,"蓝宝石I   ",35},
    {GREEN,"红宝石I   ",40},
    {GREEN,"火焰II    ",40},
    {GREEN,"水晶II    ",40},
    {GREEN,"风暴II    ",40},
    {GREEN,"大地II    ",40}
};
vector<card> c_blue = {
    {BLUE,"权裁I     ",120},
    {BLUE,"审判I     ",130},
    {BLUE,"制裁I     ",140},
    {BLUE,"惩戒I     ",150},
    {BLUE,"记忆I     ",150},
    {BLUE,"绿宝石I   ",160},
    {BLUE,"钻石I     ",200},
    {BLUE,"黑曜石II  ",210},
    {BLUE,"翡翠II    ",220},
    {BLUE,"蓝宝石II  ",230},
    {BLUE,"红宝石II  ",240}
};
vector<card> c_purple = {
    {PURPLE,"火焰III   ",300},
    {PURPLE,"水晶III   ",320},
    {PURPLE,"风暴III   ",340},
    {PURPLE,"大地III   ",360},
    {PURPLE,"权裁II    ",400},
    {PURPLE,"审判II    ",420},
    {PURPLE,"制裁II    ",440},
    {PURPLE,"惩戒II    ",460},
    {PURPLE,"记忆II    ",480}
};
vector<card> c_yellow = {
    {YELLOW,"传说之剑I ",1000},
    {YELLOW,"钻石II    ",1100},
    {YELLOW,"黑曜石III ",1200},
    {YELLOW,"翡翠III   ",1300},
    {YELLOW,"蓝宝石III ",1400},
    {YELLOW,"红宝石III ",1500},
    {YELLOW,"卡片之路I ",1600}
};
vector<card> c_red = {
    {RED,"传说之剑II",2000},
    {RED,"卡片之路II",2200},
    {RED,"最终之牌I ",5000},
    {RED,"寰宇支配I ",10000},
    {RED,"宇宙意志I ",20000},
    {RED,"虚空之眼I ",50000},
    {RED,"The End   ",100000},
    {RED,"END??     ",200000},
    {RED,"NEVER END ",789100}
};
//卡牌均价
const double white_average_money = 13;
const int white_wait_ms=100*(1*1);//在出卡时需等待多少毫秒才出卡
const double green_average_money = 36.25;
const int green_wait_ms=100*(2*2);
const double blue_average_money = 177.27;
const int blue_wait_ms=100*(3*3);
const double purple_average_money = 391.11;
const int purple_wait_ms=100*(4*4);
const double yellow_average_money = 1300;
const int yellow_wait_ms=100*(5*5);
const double red_average_money = 130922.22;
const int red_wait_ms=100*(6*6);
const int wait_ms[6]={white_wait_ms,green_wait_ms,blue_wait_ms,purple_wait_ms,yellow_wait_ms,red_wait_ms};
//卡包
//E级包 白6张 绿3张 蓝1张 13*6+36.25*3+177.27*1=364.02 -> 360$
const WORD eCardPackage[10]={WHITE,WHITE,WHITE,WHITE,WHITE,WHITE,GREEN,GREEN,GREEN,BLUE};
const double eCardPackagePrice = 360.0;
//D级包 白4张 绿4张 蓝1张 紫1张 13*4+36.25*4+177.27*1+391.11*1=765.38 -> 770$
const WORD dCardPackage[10]={WHITE,WHITE,WHITE,WHITE,GREEN,GREEN,GREEN,GREEN,BLUE,PURPLE};
const double dCardPackagePrice = 940.0;
//C级包 绿4张 蓝3张 紫2张 黄1张 36.25*4+177.27*3+391.11*2+1300*1=2759.03 ->2760
const WORD cCardPackage[10]={GREEN,GREEN,GREEN,GREEN,BLUE,BLUE,BLUE,PURPLE,PURPLE,YELLOW};
const double cCardPackagePrice = 2760.0;
//B级包 蓝3张 紫4张 黄2张 红1张 177.27*3+391.11*4+1300*2+130922.22*1=135618.47 ->135620
const WORD bCardPackage[10]={BLUE,BLUE,BLUE,PURPLE,PURPLE,PURPLE,PURPLE,YELLOW,YELLOW,RED};
const double bCardPackagePrice = 135620.0;
//A级包 紫4张 黄4张 红2张 391.11*4+1300*3+130922.22*3=398231.1 ->398230
const WORD aCardPackage[10]={PURPLE,PURPLE,PURPLE,PURPLE,YELLOW,YELLOW,YELLOW,YELLOW,RED,RED};
const double aCardPackagePrice = 398230.0;
//S级包 紫3张 黄4张 红3张 391.11*3+1300*4+130922.22*3=399139.99 ->399140
const WORD sCardPackage[10]={PURPLE,PURPLE,PURPLE,YELLOW,YELLOW,YELLOW,YELLOW,RED,RED,RED};
const double sCardPackagePrice = 399140.0;
const string cardPackageInfo[6]={
    "1. $000360|E级包 (新手) 白x6 绿x3 蓝x1",
    "2. $000940|D级包 白x4 绿x4 蓝x1 紫x1",
    "3. $002760|C级包 绿x4 蓝x3 紫x2 黄x1",
    "4. $135620|B级包 蓝x3 紫x4 黄x2 红x1",
    "5. $398230|A级包 (高级) 紫x4 黄x4 红x2",
    "6. $399140|S级包 (高级) 紫x3 黄x4 红x3"
};

string GetCardColorName(WORD color) {
    switch (color) {
        case WHITE: return "普通";
        case GREEN: return "进阶";
        case BLUE: return "高级";
        case PURPLE: return "稀有";
        case YELLOW: return "顶级";
        case RED: return "传说";
        default: return "NaN";
    }
}
int GetLevelID(WORD color) {
    switch (color) {
        case WHITE: return 0;
        case GREEN: return 1;
        case BLUE: return 2;
        case PURPLE: return 3;
        case YELLOW: return 4;
        case RED: return 5;
        default: return -1;
    }
}
//玩家卡牌库存
vector<card> MyInv;
//上次签到时间
time_t lastSignTime = 0;
//玩家金币
long long MyMoney = 1000000;

int randint(int min, int max) {
    return rand() % (max - min + 1) + min;
}

void save() {
    ofstream fout("save.dat", ios::binary);
    fout.write((char*)&MyMoney, sizeof(MyMoney));
    size_t invSize = MyInv.size();
    fout.write((char*)&invSize, sizeof(invSize));
    for (const auto& c : MyInv) {
        size_t nameLen = c.Name.size();
        fout.write((char*)&c.color, sizeof(c.color));
        fout.write((char*)&nameLen, sizeof(nameLen));
        fout.write(c.Name.c_str(), nameLen);
        fout.write((char*)&c.money, sizeof(c.money));
    }
    fout.write((char*)&lastSignTime, sizeof(lastSignTime));
    fout.close();
}
void load() {
    ifstream fin("save.dat", ios::binary);
    if (!fin) return; // 文件不存在，直接返回
    fin.read((char*)&MyMoney, sizeof(MyMoney));
    size_t invSize;
    fin.read((char*)&invSize, sizeof(invSize));
    MyInv.clear();
    for (size_t i = 0; i < invSize; ++i) {
        card c;
        size_t nameLen;
        fin.read((char*)&c.color, sizeof(c.color));
        fin.read((char*)&nameLen, sizeof(nameLen));
        c.Name.resize(nameLen);
        fin.read(&c.Name[0], nameLen);
        fin.read((char*)&c.money, sizeof(c.money));
        MyInv.push_back(c);
    }
    fin.read((char*)&lastSignTime, sizeof(lastSignTime));
    fin.close();
}

card* generateCardPackage(short type) {
    WORD tmp[10];
    switch (type) {
        case 'E':
            memcpy(tmp, eCardPackage, sizeof(eCardPackage));
            break;
        case 'D':
            memcpy(tmp, dCardPackage, sizeof(dCardPackage));
            break;
        case 'C':
            memcpy(tmp, cCardPackage, sizeof(cCardPackage));
            break;
        case 'B':
            memcpy(tmp, bCardPackage, sizeof(bCardPackage));
            break;
        case 'A':
            memcpy(tmp, aCardPackage, sizeof(aCardPackage));
            break;
        case 'S':
            memcpy(tmp, sCardPackage, sizeof(sCardPackage));
            break;
        default:
            return nullptr;
    }
    // for (int i=0;i<10;i++)cout<<GetCardColorName(tmp[i])<<" ";
    cout<<endl;
    card* ans=new card[10];
    for (int i=0;i<10;i++) {
        if (GetLevelID(tmp[i])==0)ans[i]=c_white[randint(0,c_white.size()-1)];
        else if (GetLevelID(tmp[i])==1)ans[i]=c_green[randint(0,c_green.size()-1)];
        else if (GetLevelID(tmp[i])==2)ans[i]=c_blue[randint(0,c_blue.size()-1)];
        else if (GetLevelID(tmp[i])==3)ans[i]=c_purple[randint(0,c_purple.size()-1)];
        else if (GetLevelID(tmp[i])==4)ans[i]=c_yellow[randint(0,c_yellow.size()-1)];
        else if (GetLevelID(tmp[i])==5)ans[i]=c_red[randint(0,c_red.size()-1)];
    }
    return ans;
}