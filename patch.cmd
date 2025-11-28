@ECHO OFF
PUSHD "%~dp0"
PUSHD tortoisegit
PUSHD "ext/libgit2"
ECHO 官方修正 libgit2
for %%G in (..\libgit2-*.patch) do ( type %%G | git am --3way )
POPD
ECHO 修正 Visual Studio 2022 v17.14.x 編譯出現 error C2216: 'friend' cannot be used with 'static'
git apply ../patches/VS17.14/FixC2216.patch
ECHO TortoiseMerge 增加匯出 PNG 圖檔功能
git apply ../patches/ExportPNG/TortoiseMerge.patch
xcopy ..\patches\ExportPNG\src src /E /I /Y
POPD
POPD