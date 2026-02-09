#pragma once
#include<bits/stdc++.h>
#include"data.h"
#include"ui.h"
using namespace std;
void init() {
    srand(time(0));
    load();
}
void GameMain() {
    init();
    bool running = true;
    while (running) {
        EVENT event=UI_home(MyMoney);
        if (event=='Q') {
            time_t now = time(0);
            if (now/86400 != lastSignTime/86400) {
                lastSignTime = now;
                UI_signIn(false, MyMoney);
            } else {
                UI_signIn(true, MyMoney);
            }
        }
        if (event=='C') {
            EVENT a = UI_openCard_choiceCard(MyMoney);
            card *res = generateCardPackage(a);
            if (res==nullptr) {
                cerr<<"nullptr_error";
                system("pause");
                continue;
            }
            for (int i=0;i<10;i++) {
                MyInv.push_back(res[i]);
            }
            UI_openCard_showResult(res);
            delete[] res;//内存释放好习惯
        }
        if (event=='I') {
            if (!MyInv.empty()) UI_inventory(MyInv, MyMoney);
            else MessageBox(NULL,"库存为空,无法打开背包!","提示",MB_OK|MB_ICONINFORMATION);
        }
        if (event=='E') {
            running=false;
        }
        save();
    }

}