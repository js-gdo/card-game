#pragma once
#include<iostream>
#include<Windows.h>

#include "data.h"
using namespace std;
typedef short EVENT;
void printDivider(bool ENDL=false) {
    cout<<"抽卡游戏By Lin114514抽卡游戏By Lin114514";
    if (ENDL)cout<<"\n";
}
void SetColor(WORD color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}
//(HOME UI)[可能的返回值：Q-签到 C-抽卡 I-背包 E-退出]
EVENT UI_home(long long money) {
    system("cls");
    printDivider(true);
    cout<<"HH";
    cout<<"  签到(Q)    ";
    cout<<"HH";
    cout<<" 开抽(C) ";
    cout<<"|$";
    printf("%010lld", money);
    cout<<"HH\n";
    cout<<"HH";
    cout<<"  背包(I)    ";
    cout<<"HH";
    cout<<"     退出(E)         ";
    cout<<"HH";
    cout<<"\n";
    printDivider(true);
    while (1) {
        if (GetAsyncKeyState('Q')&0x8000)return 'Q';
        if (GetAsyncKeyState('C')&0x8000)return 'C';
        if (GetAsyncKeyState('I')&0x8000)return 'I';
        if (GetAsyncKeyState('E')&0x8000)return 'E';
        Sleep(100);
    }
    /* HOME UI
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     * HH  签到(Q)    HH 开抽(C) |$0000000000HH
     * HH  背包(I)    HH     退出(E)         HH
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
    */
}
//(SIGN IN UI)[可能的返回值：S-签到成功 F-已经签到过]
EVENT UI_signIn(bool isOK/*已签到true,未签到false*/,long long &money) {
    system("cls");
    printDivider(1);
    cout<<"HH";
    cout<<"         按任意键签到......         ";
    cout<<"HH\n";
    printDivider(1);
    system("pause>nul");
    system("cls");
    if (isOK) {
        printDivider(true);
        cout<<"HH        今日已签到,请明日再来!      HH\n";
        printDivider(true);
        system("pause");
        return 'F';
    }else {
        printDivider(1);
        long long reward = 399140;
        money += reward;
        cout<<"HH      签到成功!获得399140金币!      HH\n";
        printDivider(1);
        system("pause");
        return 'S';
    }
    /* SIGNIN UI
     * (1)
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     * HH         按任意键签到......         HH
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     * (2)
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     * HH      签到成功!获得269999金币!      HH
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     * (3)
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     * HH        今日已签到,请明日再来!      HH
     * 抽卡游戏By Lin114514抽卡游戏By Lin114514
     */
}
//(OPEN CARD UI - 选择等级)[可能的返回值：E/D/C/B/A/S-对应抽到的卡牌等级]
EVENT UI_openCard_choiceCard(long long &money) {
    system("cls");
    printDivider(1);
    for (int i=0;i<6;i++) {
        cout<<"H";
        cout<<cardPackageInfo[i];
        cout<<"H\n";
    }
    cout<<"HH";
    cout<<"             请输入序号             ";
    cout<<"HH\n";
    printDivider(1);
    while (1) {
        if (GetAsyncKeyState('1')&0x8000) {
            money-=eCardPackagePrice;
            return 'E';
        }
        if (GetAsyncKeyState('2')&0x8000) {
            money-=dCardPackagePrice;
            return 'D';
        }
        if (GetAsyncKeyState('3')&0x8000) {
            money-=cCardPackagePrice;
            return 'C';
        }
        if (GetAsyncKeyState('4')&0x8000) {
            money-=bCardPackagePrice;
            return 'B';
        }
        if (GetAsyncKeyState('5')&0x8000) {
            money-=aCardPackagePrice;
            return 'A';
        }
        if (GetAsyncKeyState('6')&0x8000) {
            money-=sCardPackagePrice;
            return 'S';
        }
    }
}
//(OPEN CARD UI - 显示结果)[参数：res-抽到的10张卡牌]
void UI_openCard_showResult(card res[10]) {
    system("cls");
    printDivider(true);
    //保证卡牌名为长度10的字符串，钱数只有六位数，则
    //（例）(保证每行40个字符宽)
    // ##########|$000000|长度string|##########
    for (int i=0;i<10;i++) {
        cout<<"搜索...";
        Sleep(wait_ms[GetLevelID(res[i].color)]);
        cout<<"\r##########|$";
        printf("%06d",res[i].money);
        cout<<"|";
        SetColor(res[i].color);
        cout<<res[i].Name;
        SetColor(WHITE);
        cout<<"|##########\n";
    }
    cout<<"###############已存入库存###############\n";
    printDivider(1);
    system("pause");
}
//(Inventory UI)[参数：inv-玩家当前库存]
void UI_inventory(vector<card> inv,long long &money,int nowIndex=0) {
    Sleep(400);
    system("cls");
    printDivider(1);
    printf("##############$%010lld###############\n",money);
    if (!inv.empty()) {
        for (int i=0;i<inv.size();i++) {
            if (i==nowIndex) {
                cout<<"\033[7m";
            }
            cout<<"*";
            cout<<"\033[0m";
            cout<<"#########|$";
            printf("%06d",inv[i].money);
            cout<<"|";
            SetColor(inv[i].color);
            cout<<inv[i].Name;
            SetColor(WHITE);
            cout<<"|##########\n";
        }
    }else {
        //出现bug：当库存为空时，无法按任意键返回主界面，因为没有按键监听了，所以直接返回主界面就好了
        // return;
    }

    cout<<"\n#[↑][↓]切换,[S]出售,[;]卖全部,[ESC]返回#\n";
    printDivider(1);
    while (1) {
        if ((GetAsyncKeyState(VK_UP)&0x8000))UI_inventory(inv,money,max(0,nowIndex-1));
        if (GetAsyncKeyState(VK_DOWN)&0x8000)UI_inventory(inv,money,min((int)inv.size()-1,nowIndex+1));
        if (GetAsyncKeyState('S')&0x8000) {
            if (!inv.empty()) {
                money += inv[nowIndex].money;
                inv.erase(inv.begin() + nowIndex);
                UI_inventory(inv,money,nowIndex);
            }
        }
        if (GetAsyncKeyState(VK_OEM_1)&0x8000) {
            for (const auto& c : inv) {
                money += c.money;
            }
            inv.clear();
            return UI_inventory(inv,money,0);
        }
        if (GetAsyncKeyState(VK_ESCAPE)&0x8000) {
            return;
        }
    }
}