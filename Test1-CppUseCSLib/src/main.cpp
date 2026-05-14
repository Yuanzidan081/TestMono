#include <iostream>
#include <string>
#include "mono/metadata/mono-config.h"
#include "mono/metadata/assembly.h"
#include "mono/jit/jit.h"


int main()
{
    mono_config_parse(NULL);
    
    // 初始化程序域
    MonoDomain* monoDomain = mono_jit_init_version("embedding_mono_domain", "v4.0.30319");
    if (monoDomain == nullptr)
    {
        std::cerr << "Failed to initialize Mono JIT." << std::endl;
        return 1;
    }

    // 打开程序集
    MonoAssembly* assembly = mono_domain_assembly_open(monoDomain, "TestCSLib.dll");
    if (assembly == nullptr)
    {
        std::cerr << "Failed to open assembly." << std::endl;
        return 1;
    }

    // 获取代码块
    MonoImage* monoImage = mono_assembly_get_image(assembly);

    // 获取Class，传入命名空间和类名
    MonoClass* entityClass  = mono_class_from_name(monoImage, "TestCSLib", "TestDll");

    // 实例化类
    MonoObject* instance = mono_object_new(monoDomain, entityClass);

    // 获取类中的构造函数
    MonoMethod* constructorMethod = mono_class_get_method_from_name(entityClass, ".ctor", 0);
    MonoObject* exception = NULL;

    mono_runtime_invoke(constructorMethod, instance, NULL, &exception);

    // 获取类中的相应方法
    MonoMethod* processMethod = mono_class_get_method_from_name(entityClass, "Add", 2);
    exception = NULL;

    void* args[2];
    args[0] = new int(5);
    args[1] = new int(10);

    // 调用方法
    // 如果调用的是静态方法，第二个参数必须是空
    MonoObject* result = mono_runtime_invoke(processMethod, instance, args, &exception);

    if (exception != NULL)
    {
        std::cerr << "Exception occurred while invoking method." << std::endl;
        return 1;
    }

    int int_result = *(int*)mono_object_unbox(result);
    std::cout << "int_result: " << int_result << std::endl;

    // 清理 Mono
    mono_jit_cleanup(monoDomain);
    return 0;
}
