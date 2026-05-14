mono测试工程

+ 操作系统：Win10
+ 编译环境：Visual Studio 2022

# How to Start

```bash
cmake -S . -B build -G "Visual Studio 17 2022"
cmake --build build
cd .\build\Debug
.\TestMono.exe
```


# Test 1

测试C++调用mono

调试，打开命令行：

```bash
$env:MONO_LOG_LEVEL='debug'  
$env:MONO_LOG_MASK='asm'
```

开启调试环境变量设置：

![](./images/Test_1/result-debug.png)

不开启调试环境变量设置：

![](./images/Test_1/result-nodebug.png)

相关参考

1. [为啥不在你的引擎中嵌入Mono？](https://zhuanlan.zhihu.com/p/36582629)
2. [Embedding Mono](https://www.mono-project.com/docs/advanced/embedding/)