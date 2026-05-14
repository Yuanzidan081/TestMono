using System.Collections;
using System.Collections.Generic;
using System.Runtime.InteropServices;

public class CppInterface
{
    [DllImport("TestPInvokeLib")]
    public static extern int Add(int a, int b);
}
