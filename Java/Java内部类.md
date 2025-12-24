> 本文由 [简悦 SimpRead](http://ksria.com/simpread/) 转码， 原文地址 https://blog.csdn.net/hacker_zhidian/article/details/82193100 版权声明：尊重作者劳动成果，转载请声明出处，谢谢！ https://blog.csdn.net/Hacker_ZhiDian/article/details/82193100 <link rel="stylesheet" href="https://csdnimg.cn/release/phoenix/template/css/ck_htmledit_views-cd6c485e8b.css">  

`*本篇文章已授权微信公众号 guolin_blog （郭霖）独家发布`

### <a></a>文章目录

*   [前言](#_3)

*   [普通内部类](#_7)
*   [静态内部类](#_66)
*   [匿名内部类](#_111)
*   [局部内部类](#_173)
*   [内部类的嵌套](#_227)
*   [深入理解内部类](#_237)
*   [内部类和多重继承](#_294)
*   [内部类和内存泄露](#_346)

## <a></a><a id="_3" target="_blank"></a>前言

内部类在 Java 里面算是非常常见的一个功能了，在日常开发中我们肯定多多少少都用过，这里总结一下关于 Java 中内部类的相关知识点和一些使用内部类时需要注意的点。
从种类上说，内部类可以分为四类：普通内部类、静态内部类、匿名内部类、局部内部类。我们来一个个看：

#### <a id="_7" target="_blank"></a>普通内部类

这个是最常见的内部类之一了，其定义也很简单，在一个类里面作为类的一个字段直接定义就可以了，例：

```
public class InnerClassTest {

    public class InnerClassA {

    }
}

```

在这里 `InnerClassA` 类为 `InnerClassTest` 类的普通内部类，在这种定义方式下，**普通内部类对象依赖外部类对象而存在**，即在创建一个普通内部类对象时首先需要创建其外部类对象，我们在创建上面代码中的 `InnerClassA` 对象时先要创建 `InnerClassTest` 对象，例：

```
public class InnerClassTest {

    public int outField1 = 1;
    protected int outField2 = 2;
    int outField3 = 3;
    private int outField4 = 4;

    public InnerClassTest() {
        // 在外部类对象内部，直接通过 new InnerClass(); 创建内部类对象
        InnerClassA innerObj = new InnerClassA();
        System.out.println("创建 " + this.getClass().getSimpleName() + " 对象");
        System.out.println("其内部类的 field1 字段的值为: " + innerObj.field1);
        System.out.println("其内部类的 field2 字段的值为: " + innerObj.field2);
        System.out.println("其内部类的 field3 字段的值为: " + innerObj.field3);
        System.out.println("其内部类的 field4 字段的值为: " + innerObj.field4);
    }

    public class InnerClassA {
        public int field1 = 5;
        protected int field2 = 6;
        int field3 = 7;
        private int field4 = 8;
//        static int field5 = 5; // 编译错误！普通内部类中不能定义 static 属性

        public InnerClassA() {
            System.out.println("创建 " + this.getClass().getSimpleName() + " 对象");
            System.out.println("其外部类的 outField1 字段的值为: " + outField1);
            System.out.println("其外部类的 outField2 字段的值为: " + outField2);
            System.out.println("其外部类的 outField3 字段的值为: " + outField3);
            System.out.println("其外部类的 outField4 字段的值为: " + outField4);
        }
    }

    public static void main(String[] args) {
        InnerClassTest outerObj = new InnerClassTest();
        // 不在外部类内部，使用：外部类对象. new 内部类构造器(); 的方式创建内部类对象
//        InnerClassA innerObj = outerObj.new InnerClassA();
    }
}

```

这里的内部类就像外部类声明的一个属性字段一样，因此其的对象时依附于外部类对象而存在的，我们来看一下结果：
![](https://img-blog.csdn.net/20181022125507774?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
我们注意到，内部类对象可以访问外部类对象中所有访问权限的字段，同时，外部类对象也可以通过内部类的对象引用来访问内部类中定义的所有访问权限的字段，后面我们将从源码里面分析具体的原因。
我们下面来看一下静态内部类：

#### <a id="_66" target="_blank"></a>静态内部类

我们知道，一个类的静态成员独立于这个类的任何一个对象存在，只要在具有访问权限的地方，我们就可以通过 `类名.静态成员名` 的形式来访问这个静态成员，同样的，静态内部类也是作为一个外部类的静态成员而存在，**创建一个类的静态内部类对象不需要依赖其外部类对象**。例：

```
public class InnerClassTest {
	public int field1 = 1;

	public InnerClassTest() {
		System.out.println("创建 " + this.getClass().getSimpleName() + " 对象");
        // 创建静态内部类对象
        StaticClass innerObj = new StaticClass();
        System.out.println("其内部类的 field1 字段的值为: " + innerObj.field1);
        System.out.println("其内部类的 field2 字段的值为: " + innerObj.field2);
        System.out.println("其内部类的 field3 字段的值为: " + innerObj.field3);
        System.out.println("其内部类的 field4 字段的值为: " + innerObj.field4);
    }

    static class StaticClass {

        public int field1 = 1;
        protected int field2 = 2;
        int field3 = 3;
        private int field4 = 4;
        // 静态内部类中可以定义 static 属性
        static int field5 = 5;

        public StaticClass() {
            System.out.println("创建 " + StaticClass.class.getSimpleName() + " 对象");
//            System.out.println("其外部类的 field1 字段的值为: " + field1); // 编译错误！！
        }
    }

    public static void main(String[] args) {
	    // 无需依赖外部类对象，直接创建内部类对象
//        InnerClassTest.StaticClass staticClassObj = new InnerClassTest.StaticClass();
		InnerClassTest outerObj = new InnerClassTest();
    }
}

```

结果：
![](https://img-blog.csdn.net/20180829222924401?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)

可以看到，静态内部类就像外部类的一个静态成员一样，创建其对象无需依赖外部类对象（访问一个类的静态成员也无需依赖这个类的对象，因为它是独立于所有类的对象的）。但是于此同时，静态内部类中也无法访问外部类的**非静态成员**，因为外部类的非静态成员是属于每一个外部类对象的，而本身静态内部类就是独立外部类对象存在的，所以静态内部类不能访问外部类的非静态成员，而外部类依然可以访问静态内部类对象的所有访问权限的成员，这一点和普通内部类无异。

#### <a id="_111" target="_blank"></a>匿名内部类

匿名内部类有多种形式，其中最常见的一种形式莫过于在方法参数中新建一个接口对象 / 类对象，并且实现这个接口声明 / 类中原有的方法了：

```
public class InnerClassTest {

    public int field1 = 1;
    protected int field2 = 2;
    int field3 = 3;
    private int field4 = 4;

    public InnerClassTest() {
        System.out.println("创建 " + this.getClass().getSimpleName() + " 对象");
    }
    // 自定义接口
	interface OnClickListener {
        void onClick(Object obj);
    }

    private void anonymousClassTest() {
        // 在这个过程中会新建一个匿名内部类对象，
        // 这个匿名内部类实现了 OnClickListener 接口并重写 onClick 方法
        OnClickListener clickListener = new OnClickListener() {
	        // 可以在内部类中定义属性，但是只能在当前内部类中使用，
	        // 无法在外部类中使用，因为外部类无法获取当前匿名内部类的类名，
	        // 也就无法创建匿名内部类的对象
	        int field = 1;

            @Override
            public void onClick(Object obj) {
                System.out.println("对象 " + obj + " 被点击");
                System.out.println("其外部类的 field1 字段的值为: " + field1);
                System.out.println("其外部类的 field2 字段的值为: " + field2);
                System.out.println("其外部类的 field3 字段的值为: " + field3);
                System.out.println("其外部类的 field4 字段的值为: " + field4);
            }
        };
        // new Object() 过程会新建一个匿名内部类，继承于 Object 类，
        // 并重写了 toString() 方法
        clickListener.onClick(new Object() {
            @Override
            public String toString() {
                return "obj1";
            }
        });
    }

    public static void main(String[] args) {
        InnerClassTest outObj = new InnerClassTest();
        outObj.anonymousClassTest();
    }
}

```

来看看结果：
![](https://img-blog.csdn.net/2018082922581233?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
上面的代码中展示了常见的两种使用匿名内部类的情况：
1、直接 new 一个接口，并实现这个接口声明的方法，在这个过程其实会创建一个匿名内部类实现这个接口，并重写接口声明的方法，然后再创建一个这个匿名内部类的对象并赋值给前面的 `OnClickListener` 类型的引用；
2、new 一个已经存在的类 / 抽象类，并且选择性的实现这个类中的一个或者多个**非 final** 的方法，这个过程会创建一个匿名内部类对象继承对应的类 / 抽象类，并且重写对应的方法。

同样的，在匿名内部类中可以使用外部类的属性，但是外部类却不能使用匿名内部类中定义的属性，因为是匿名内部类，因此在外部类中无法获取这个类的类名，也就无法得到属性信息。

#### <a id="_173" target="_blank"></a>局部内部类

局部内部类使用的比较少，其声明在一个方法体 / 一段代码块的内部，而且不在定义类的定义域之内便无法使用，其提供的功能使用匿名内部类都可以实现，而本身匿名内部类可以写得比它更简洁，因此局部内部类用的比较少。来看一个局部内部类的小例子：

```
public class InnerClassTest {

    public int field1 = 1;
    protected int field2 = 2;
    int field3 = 3;
    private int field4 = 4;

    public InnerClassTest() {
        System.out.println("创建 " + this.getClass().getSimpleName() + " 对象");
    }

    private void localInnerClassTest() {
	    // 局部内部类 A，只能在当前方法中使用
        class A {
	        // static int field = 1; // 编译错误！局部内部类中不能定义 static 字段
            public A() {
	            System.out.println("创建 " + A.class.getSimpleName() + " 对象");
                System.out.println("其外部类的 field1 字段的值为: " + field1);
                System.out.println("其外部类的 field2 字段的值为: " + field2);
                System.out.println("其外部类的 field3 字段的值为: " + field3);
                System.out.println("其外部类的 field4 字段的值为: " + field4);
            }
        }
        A a = new A();
        if (true) {
	        // 局部内部类 B，只能在当前代码块中使用
            class B {
                public B() {
	                System.out.println("创建 " + B.class.getSimpleName() + " 对象");
                    System.out.println("其外部类的 field1 字段的值为: " + field1);
                    System.out.println("其外部类的 field2 字段的值为: " + field2);
                    System.out.println("其外部类的 field3 字段的值为: " + field3);
                    System.out.println("其外部类的 field4 字段的值为: " + field4);
                }
            }
            B b = new B();
        }
//        B b1 = new B(); // 编译错误！不在类 B 的定义域内，找不到类 B，
    }

    public static void main(String[] args) {
        InnerClassTest outObj = new InnerClassTest();
        outObj.localInnerClassTest();
    }
}

```

同样的，在局部内部类里面可以访问外部类对象的所有访问权限的字段，而外部类却不能访问局部内部类中定义的字段，因为局部内部类的定义只在其特定的方法体 / 代码块中有效，一旦出了这个定义域，那么其定义就失效了，就像代码注释中描述的那样，即外部类不能获取局部内部类的对象，因而无法访问局部内部类的字段。最后看看运行结果：
![](https://img-blog.csdn.net/20180829232517151?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)

#### <a id="_227" target="_blank"></a>内部类的嵌套

内部类的嵌套，即为内部类中再定义内部类，这个问题从内部类的分类角度去考虑比较合适：
普通内部类：在这里我们可以把它看成一个外部类的普通成员方法，在其内部可以定义普通内部类（嵌套的普通内部类），但是无法定义 `static` 修饰的内部类，就像你无法在成员方法中定义 `static` 类型的变量一样，当然也可以定义匿名内部类和局部内部类；

静态内部类：因为这个类独立于外部类对象而存在，我们完全可以将其拿出来，去掉修饰它的 `static` 关键字，他就是一个完整的类，因此在静态内部类内部可以定义普通内部类，也可以定义静态内部类，同时也可以定义 `static` 成员；

匿名内部类：和普通内部类一样，定义的普通内部类只能在这个匿名内部类中使用，定义的局部内部类只能在对应定义域内使用；

局部内部类：和匿名内部类一样，但是嵌套定义的内部类只能在对应定义域内使用。

#### <a id="_237" target="_blank"></a>深入理解内部类

不知道小伙伴们对上面的代码有没有产生疑惑：非静态内部类可以访问外部类所有访问权限修饰的字段（即包括了 `private` 权限的），同时，外部类也可以访问内部类的所有访问权限修饰的字段。而我们知道，`private` 权限的字段只能被当前类本身访问。然而在上面我们确实在代码中直接访问了对应外部类 / 内部类的 `private` 权限的字段，要解除这个疑惑，只能从编译出来的类下手了，为了简便，这里采用下面的代码进行测试：

```
public class InnerClassTest {

	int field1 = 1;
	private int field2 = 2;

	public InnerClassTest() {
		InnerClassA inner = new InnerClassA();
		int v = inner.x2;
	}

    public class InnerClassA {
		int x1 = field1;
		private int x2 = field2;
    }
}

```

我在外部类中定义了一个默认访问权限（同一个包内的类可以访问）的字段 `field1`， 和一个 `private` 权限的字段 `field2` ，并且定义了一个内部类 `InnerClassA` ，并且在这个内部类中也同样定义了两个和外部类中定义的相同修饰权限的字段，并且访问了外部类对应的字段。最后在外部类的构造方法中我定义了一个方法内变量赋值为内部类中 `private` 权限的字段。我们用 `javac` 命令（`javac InnerClassTest.java`）编译这个 `.java` 文件，会得到两个 `.classs` 文件：
`InnerClassTest.class` 和 `InnerClassTest$InnerClassA.class`，我们再用 `javap -c` 命令（`javap -c InnerClassTest` 和 `javap -c InnerClassTest$InnerClassA`）分别反编译这两个 `.class` 文件，`InnerClassTest.class` 的字节码如下：

![](https://img-blog.csdn.net/20180830215803663?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
我们注意到字节码中多了一个默认修饰权限并且名为 `access$100` 的静态方法，其接受一个 `InnerClassTest` 类型的参数，即其接受一个外部类对象作为参数，方法内部用三条指令取到参数对象的 `field2` 字段的值并返回。由此，我们现在大概能猜到内部类对象是怎么取到外部类的 `private` 权限的字段了：就是通过这个外部类提供的静态方法。
类似的，我们注意到 24 行字节码指令 `invokestatic` ，这里代表执行了一个静态方法，而后面的注释也写的很清楚，调用的是 `InnerClassTest$InnerClassA.access$000` 方法，即调用了内部类中名为 `access$000` 的静态方法，根据我们上面的外部类字节码规律，我们也能猜到这个方法就是内部类编译过程中编译器自动生成的，那么我们赶紧来看一下 `InnerClassTest$InnerClassA` 类的字节码吧：
![](https://img-blog.csdn.net/20180830223317248?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
果然，我们在这里发现了名为 `access$000` 的静态方法，并且这个静态方法接受一个 `InnerClassTest$InnerClassA` 类型的参数，方法的作用也很简单：返回参数代表的内部类对象的 `x2` 字段值。
我们还注意到编译器给内部类提供了一个接受 `InnerClassTest` 类型对象（即外部类对象）的构造方法，内部类本身还定义了一个名为 `this$0` 的 `InnerClassTest` 类型的引用，这个引用在构造方法中指向了参数所对应的外部类对象。
最后，我们在 25 行字节码指令发现：内部类的构造方法通过 `invokestatic` 指令执行外部类的 `access$100` 静态方法（在 `InnerClassTest` 的字节码中已经介绍了）得到外部类对象的 `field2` 字段的值，并且在后面赋值给 `x2` 字段。这样的话内部类就成功的通过外部类提供的静态方法得到了对应外部类对象的 `field2` 。

上面我们只是对普通内部类进行了分析，但其实匿名内部类和局部内部类的原理和普通内部类是类似的，只是在访问上有些不同：外部类无法访问匿名内部类和局部内部类对象的字段，**因为外部类根本就不知道匿名内部类 / 局部内部类的类型信息（匿名内部类的类名被隐匿，局部内部类只能在定义域内使用）**。但是匿名内部类和局部内部类却可以访问外部类的私有成员，原理也是通过外部类提供的静态方法来得到对应外部类对象的私有成员的值。而对于静态内部类来说，因为其实独立于外部类对象而存在，因此编译器不会为静态内部类对象提供外部类对象的引用，因为静态内部类对象的创建根本不需要外部类对象支持。但是外部类对象还是可以访问静态内部类对象的私有成员，因为外部类可以知道静态内部类的类型信息，即可以得到静态内部类的对象，那么就可以通过静态内部类提供的静态方法来获得对应的私有成员值。来看一个简单的代码证明：

```
public class InnerClassTest {

	int field1 = 1;
	private int field2 = 2;

	public InnerClassTest() {
		InnerClassA inner = new InnerClassA();
		int v = inner.x2;
	}

	// 这里改成了静态内部类，因而不能访问外部类的非静态成员
    public static class InnerClassA {
		private int x2 = 0;
    }
}

```

同样的编译步骤，得到了两个 `.class` 文件，这里看一下内部类的 `.class` 文件反编译的字节码 `InnerClassTest$InnerClassA`：
![](https://img-blog.csdn.net/20180830224707413?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
仔细看一下，确实没有找到指向外部类对象的引用，编译器只为这个静态内部类提供了一个无参构造方法。
而且因为外部类对象需要访问当前类的私有成员，编译器给这个静态内部类生成了一个名为 `access$000` 的静态方法，作用已不用我多说了。如果我们不看类名，这个类完全可以作为一个普通的外部类来看，这正是静态内部类和其余的内部类的区别所在：**静态内部类对象不依赖其外部类对象存在，而其余的内部类对象必须依赖其外部类对象而存在**。

OK，到这里问题都得到了解释：**在非静态内部类访问外部类私有成员 / 外部类访问内部类私有成员 的时候，对应的外部类 / 外部类会生成一个静态方法，用来返回对应私有成员的值，而对应外部类对象 / 内部类对象通过调用其内部类 / 外部类提供的静态方法来获取对应的私有成员的值。**

#### <a id="_294" target="_blank"></a>内部类和多重继承

我们已经知道，Java 中的类不允许多重继承，也就是说 Java 中的类只能有一个直接父类，而 Java 本身提供了内部类的机制，这是否可以在一定程度上弥补 Java 不允许多重继承的缺陷呢？我们这样来思考这个问题：假设我们有三个基类分别为 `A`、`B`、`C`，我们希望有一个类 `D` 达成这样的功能：通过这个 `D` 类的对象，可以同时产生 `A` 、`B` 、`C` 类的对象，通过刚刚的内部类的介绍，我们也应该想到了怎么完成这个需求了，创建一个类 `D.java`：

```
class A {}

class B {}

class C {}

public class D extends A {

	// 内部类，继承 B 类
	class InnerClassB extends B {
	}

	// 内部类，继承 C 类
	class InnerClassC extends C {
	}

	// 生成一个 B 类对象
	public B makeB() {
		return new InnerClassB();
	}

	// 生成一个 C 类对象
	public C makeC() {
		return new InnerClassC();
	}

	public static void testA(A a) {
	    // ...
	}

	public static void testB(B b) {
	    // ...
	}

	public static void testC(C c) {
	    // ...
	}

	public static void main(String[] args) {
		D d = new D();
		testA(d);
		testB(d.makeB());
		testC(d.makeC());
	}
}

```

程序正确运行。而且因为普通内部类可以访问外部类的所有成员并且外部类也可以访问普通内部类的所有成员，因此这种方式在某种程度上可以说是 Java 多重继承的一种实现机制。但是这种方法也是有一定代价的，首先这种结构在一定程度上破坏了类结构，一般来说，建议一个 `.java` 文件只包含一个类，除非两个类之间有非常明确的依赖关系（比如说某种汽车和其专用型号的轮子），或者说一个类本来就是为了辅助另一个类而存在的（比如说上篇文章介绍的 `HashMap` 类和其内部用于遍历其元素的 `HashIterator` 类），那么这个时候使用内部类会有较好代码结构和实现效果。而在其他情况，将类分开写会有较好的代码可读性和代码维护性。

#### <a id="_346" target="_blank"></a>内部类和内存泄露

在这一小节开始前介绍一下什么是内存泄露：即指在内存中存在一些其内存空间可以被回收的对象因为某些原因又没有被回收，因此产生了内存泄露，如果应用程序频繁发生内存泄露可能会产生很严重的后果（内存中可用的空间不足导致程序崩溃，甚至导致整个系统卡死）。
听起来怪吓人的，这个问题在一些需要开发者手动申请和释放内存的编程语言（C/C++）中会比较容易产生，因为开发者申请的内存需要手动释放，如果忘记了就会导致内存泄露，举个简单的例子（C++）：

```
#include <iostream>

int main() {
	// 申请一段内存，空间为 100 个 int 元素所占的字节数
	int *p = new int[100];
	// C++ 11
	p = nullptr;
	return 0;
}

```

在这段代码里我有意而为之：在为指针 p 申请完内存之后将其直接赋值为 `nullptr` ，这是 `C++ 11` 中一个表示空指针的关键字，我们平时常用的 NULL 只是一个值为 0 的常量值，在进行方法重载传参的时候可能会引起混淆。之后我直接返回了，虽然在程序结束之后操作系统会回收我们程序中申请的内存，但是不可否认的是上面的代码确实产生了内存泄露（申请的 100 个 int 元素所占的内存无法被回收）。这只是一个最简单不过的例子。我们在写这类程序的时候当动态申请的内存不再使用时，应该要主动释放申请的内存：

```
#include <iostream>

int main() {
	// 申请一段内存，空间为 100 个 int 元素所占的字节数
	int *p = new int[100];
	// 释放 p 指针所指向的内存空间
	delete[] p;
	// C++ 11
	p = nullptr;
	return 0;
}

```

而在 Java 中，因为 JVM 有垃圾回收功能，对于我们自己创建的对象无需手动回收这些对象的内存空间，这种机制确实在一定程度上减轻了开发者的负担，但是也增加了开发者对 JVM 垃圾回收机制的依赖性，从某个方面来说，也是弱化了开发者防止内存泄露的意识。当然，JVM 的垃圾回收机制的利是远远大于弊的，只是我们在开发过程中不应该丧失了这种对象和内存的意识。

回到正题，内部类和内存泄露又有什么关系呢？在继续阅读之前，请确保你对 JVM 的在进行垃圾回收时如何找出内存中不再需要的对象有一定的了解，如果你对这个过程不太了解，你可以参考一下 [这篇文章](https://blog.csdn.net/Hacker_ZhiDian/article/details/81219657#finalize) 中对这个过程的简单介绍。我们在上面已经知道了，创建非静态内部类的对象时，新建的非静态内部类对象会持有对外部类对象的引用，这个我们在上面的源码反编译中已经介绍过了，正是因为非静态内部类对象会持有外部类对象的引用，因此如果说这个非静态内部类对象因为某些原因无法被回收，就会导致这个外部类对象也无法被回收，这个听起来是有道理的，因为我们在上文也已经介绍了：非静态内部类对象依赖于外部类对象而存在，所以内部类对象没被回收，其外部类对象自然也不能被回收。但是可能存在这种情况：非静态内部类对象在某个时刻已经不在被使用，或者说这个内部类对象可以在不影响程序正确运行的情况下被回收，而因为我们对这个内部类的使用不当而使得其无法被 JVM 回收，同时会导致其外部类对象无法被回收，即为发生内存泄露。那么这个 “使用不当” 具体指的是哪个方面呢？看一个简单的例子，新建一个 `MemoryLeakTest` 的类：

```
public class MemoryLeakTest {

    // 抽象类，模拟一些组件的基类
    abstract static class Component {

        final void create() {
            onCreate();
        }

        final void destroy() {
            onDestroy();
        }

        // 子类实现，模拟组件创建的过程
        abstract void onCreate();

        // 子类实现，模拟组件摧毁的过程
        abstract void onDestroy();

    }

    // 具体某个组件
    static class MyComponent extends Component {
	    // 组件中窗口的单击事件监听器
        static OnClickListener clickListener;
        // 模拟组件中的窗口
        MyWindow myWindow;

        @Override
        void onCreate() {
            // 执行组件内一些资源初始化的代码
            clickListener = new OnClickListener() {
                @Override
                public void onClick(Object obj) {
                    System.out.println("对象 " + obj + " 被单击");
                }
            };
            // 新建我的窗口对象，并设置其单击事件监听器
            myWindow = new MyWindow();
            myWindow.setClickListener(clickListener);
        }

        @Override
        void onDestroy() {
            // 执行组件内一些资源回收的代码
            myWindow.removeClickListener();
        }
    }

    // 我的窗口类，模拟一个可视化控件
    static class MyWindow {
        OnClickListener clickListener;

        // 设置当前控件的单击事件监听器
        void setClickListener(OnClickListener clickListener) {
            this.clickListener = clickListener;
        }

        // 移除当前控件的单击事件监听器
        void removeClickListener() {
            this.clickListener = null;
        }

    }

    // 对象的单击事件的监听接口
    public interface OnClickListener {
        void onClick(Object obj);
    }

    public static void main(String[] args) {
        MyComponent myComponent = new MyComponent();
        myComponent.create();
        myComponent.destroy();
        // myComponent 引用置为 null，排除它的干扰
        myComponent = null;
        // 调用 JVM 的垃圾回收动作，回收无用对象
        System.gc();

        System.out.println("");
    }
}

```

我们在代码中添加一些断点，然后采用 debug 模式查看：
![](https://img-blog.csdn.net/20180903231653703?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
程序执行到 72 行代码，此时 72 行代码还未执行，因此 `myComponent` 引用和其对象还未创建，继续执行：
![](https://img-blog.csdn.net/20180903231757126?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
这里成功创建了一个 `MyComponent` 对象，但是其 `create` 方法还未执行，所以 `myWindow` 字段为 null，这里可能有小伙伴会问了，`myComponent` 对象的 `clickListener` 字段呢？怎么不见了？其实这和我们在代码中定义 `clickListener` 字段的形式有关，我们定义的是 `static OnClickListener clickListener;` ，因此 `clickListener` 是一个静态字段，**其在类加载的完成的时候储存在 JVM 中内存区域的 `方法区` 中，而创建的 Java 对象储存在 JVM 的堆内存中**，两者不在同一块内存区域。关于这些细节，想深入了解的小伙伴建议阅读《深入理解 JVM 虚拟机》。好了，我们继续执行代码：
![](https://img-blog.csdn.net/20180903232403696?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
`myComponent.create` 方法执行完成之后创建了 `OnClickListener` 内部类对象，并且为 `myWindow` 对象设置 `OnCLickListener` 单击事件监听。我们继续：
![](https://img-blog.csdn.net/20180903232530936?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
`myComponent.destroy` 方法执行完成之后，`myWindow.removeClickListener` 方法也执行完成，此时 `myWindow` 对象中的 `clickListener` 字段为 null。我们继续：
![](https://img-blog.csdn.net/20180903232732610?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
代码执行到了 80 行，在此之前，所有的代码和解释都没有什么难度，跟着运行图走，一切都那么顺利成章，其实这张图的运行结果也很好理解，只不过图中的文字需要思考一下：`myComponent` 引用指向的对象真的被回收了吗？要解答这个问题，我们需要借助 Java 中提供的内存分析工具 `jvisualvm` (以前它还不叫这个名字…），它一般在你安装 JDK 的目录下的 `bin` 子目录下：
![](https://img-blog.csdn.net/20180903233158416?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
我们运行这个程序：
![](https://img-blog.csdn.net/2018090323324055?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
在程序左边可以找到我们当前正在执行的 Java 进程，双击进入：
![](https://img-blog.csdn.net/20180903233328504?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
单击 tab 中的 `监视` 选项卡，可以看到当前正在执行的 Java 进程的一些资源占用信息，当然我们现在的主要目的是分析内存，那么们单击右上角的 `堆 Dump` ：
![](https://img-blog.csdn.net/20180903233538623?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)
在这个界面，单击 `类` 选项卡，会出现当前 Java 进程中用到的所有的类，我们已经知道我们要查找的类的对象只创建了一个，因此我们根据右上角的 `实例数` 来进行排除：我们成功的找到了我们创建的对象！而这样也意味着当我们在上面代码中调用 JVM 的垃圾回收动作没有回收这三个对象，这其实就是一个真真切切的内存泄露！因为我们将 `main` 方法中的 `myComponent` 引用赋值为 null，就意味着我们已经不再使用这个组件和里面的一些子组件（`MyWindow` 对象），即这个组件和其内部的一些组件应该被回收。但是调用 JVM 的垃圾回收却并没有将其对应的对象回收。造成这个问题的原因在哪呢？
其实就在于我们刚刚在 `MyComponent` 类中定义的 `clickListener` 字段，我们在代码中将其定义成了 `static` 类型的，同时这个字段又指向了一个匿名内部类对象（在 `create` 方法中 创建了一个 `OnClickListener` 接口对象，即通过一个匿名内部类实现这个接口并创建其对象），根据 JVM 寻找和标记无用对象的规则（可达性分析算法），其会将 `clickListener` 字段作为一个 “root” ，并通过它来寻找还有用的对象，在这个例子中，`clickListener` 字段指向一个匿名内部类对象，这个匿名内部类对象有一个外部类对象（`MyComponent` 类型的对象）的引用，而外部类对象中又有一个 `MyWindow` 类型的对象引用。因此 JVM 会将这三个对象都视为有用的对象不会回收。用图来解释吧：
![](https://img-blog.csdn.net/20180903235328653?watermark/2/text/aHR0cHM6Ly9ibG9nLmNzZG4ubmV0L0hhY2tlcl9aaGlEaWFu/font/5a6L5L2T/fontsize/400/fill/I0JBQkFCMA==/dissolve/70)

Ok，通过这个过程，相信你已经理解了造成此次内存泄露的原因了，那么我们该如何解决呢？对于当前这个例子，我们只需要改一些代码：
1、把 `MyComponent` 类中的 `clickListener` 字段前面的 `static` 修饰符去掉就可以了（`static OnClickListener clickListener;` -> `OnClickListener clickListener;`），这样的话 `clickListener` 指向的对象，就作为 `MyComponent` 类的对象的一部分了，在 `MyComponent` 对象被回收时里面的子组件也会被回收。同时它们之间也只是互相引用（`MyComponent` 外部类对象中有一个指向 `OnClickListener` 内部类对象的引用，`OnClickListener` 内部类对象有一个指向 `MyComponent` 外部类对象的引用），根据 JVM 的 “可达性分析” 算法，在两个对象都不再被外部使用时，JVM 的垃圾回收机制是可以标记并回收这两个对象的。
虽然不强制要求你在 `MyComponent` 类中的 `onDestroy` 方法中将其 `clickListener` 引用赋值为 null，但是我还是建议你这样做，因为这样更能确保你的程序的安全性（减少发生内存泄露的机率，毕竟匿名内部类对象会持有外部类对象的引用），**在某个组件被销毁时将其内部的一些子组件进行合理的处理是一个很好的习惯。**
2、你也可以自定义一个静态内部类或者是另外自定义一个类文件，并实现 `OnClickListener` 接口，之后通过这个类创建对象，这样就可以避免通过非静态内部类的形式创建 `OnClickListener` 对象增加内存泄露的可能性。

##### 避免内存泄漏

那么我们在日常开发中怎么合理的使用内部类来避免产生内存泄露呢？这里给出一点我个人的理解：
1、能用静态内部类就尽量使用静态内部类，从上文中我们也知道了，静态内部类的对象创建不依赖外部类对象，即静态内部对象不会持有外部类对象的引用，自然不会因为静态内部类对象而导致内存泄露，所以如果你的内部类中不需要访问外部类中的一些非 `static` 成员，那么请把这个内部类改造成静态内部类；

2、对于一些自定义类的对象，慎用 `static` 关键字修饰（除非这个类的对象的声明周期确实应该很长），我们已经知道，JVM 在进行垃圾回收时会将 `static` 关键字修饰的一些静态字段作为 “root” 来进行存活对象的查找，所以程序中 `static` 修饰的对象越多，对应的 “root” 也就越多，每一次 JVM 能回收的对象就越少。
当然这并不是建议你不使用 `static` 关键字，只是在使用这个关键字之前可以考虑一下这个对象使用 `static` 关键字修饰对程序的执行确实更有利吗？

3、为某些组件（大型）提供一个当这个大型组件需要被回收的时候用于合理处理其中的一些小组件的方法（例如上面代码中 `MyComponent` 的 `onDestroy` 方法），在这个方法中，确保正确的处理一些需要处理的对象（将某些引用置为 null、释放一些其他（CPU…）资源）。

好了，关于 Java 内部类的介绍就到这里了，通过这篇文章相信你对 Java 内部类已经有了一个比较深入的理解。
如果博客中有什么不正确的地方，还请多多指点。如果这篇文章对您有帮助，请不要吝啬您的赞，欢迎继续关注我的其他文章。

谢谢观看。。。

<link href="https://csdnimg.cn/release/phoenix/mdeditor/markdown_views-e44c3c0e64.css" rel="stylesheet">