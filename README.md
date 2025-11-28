# TortoiseGit added
對 TortoiseGit 增加額外功能

*  TortoiseGitMerge 增加匯出 PNG 圖檔 (已知問題抓圖方式 Windows 7 不支援而 Windows 10 正常)

### **前置作業**
---
1. 抓取原始碼
* 方式一自動抓取所有子模組
```cmd
git clone --recursive https://github.com/CL168-Art/tortoisegit_added.git D:\tortoisegit_added
```
* 方式二手動抓取子模組
```cmd
git clone https://github.com/CL168-Art/tortoisegit_added.git D:\tortoisegit_added
cd D:\tortoisegit_added
git submodule update --init
cd tortoisegit
git submodule update --init
```
2. 至 TortoiseGit added 資料夾執行修正及增加功能
```cmd
cd D:\tortoisegit_added
patch.cmd
```

### **編譯**
---
1. 編譯環境參考 tortoisegit\build.txt
2. Visual Studio 2022 開啟 tortoisegit\src\TortoiseGit.sln
3. 單獨編譯 TortoiseGitMerge 專案

### **TortoiseGit 呼叫自定 TortoiseGitMerge 版**
---
1. 進到 TortoiseGit > Settings
2. 修改 Diff Viewer > 原 TortoiseGitMerge 改為 External
3. External 設定值如下
```cmd
D:\tortoisegit_added\tortoisegit\bin\Release64\bin\TortoiseGitMerge.exe /diff /base:%base /mine:%mine /basename:%bname /minename:%yname
```
