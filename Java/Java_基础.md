<!-- TOC -->

- [数据类型](#数据类型)
    - [基本类型](#基本类型)
    - [类型初始化](#类型初始化)
    - [包装类型](#包装类型)
    - [缓存池](#缓存池)
- [String](#string)
    - [概览](#概览)
    - [不可变的好处](#不可变的好处)
    - [String, StringBuffer and StringBuilder](#string-stringbuffer-and-stringbuilder)
    - [String Pool](#string-pool)
    - [new String("abc")](#new-stringabc)
- [enum枚举类型](#enum枚举类型)
- [运算](#运算)
    - [==](#)
    - [逻辑运算符 && 位运算](#逻辑运算符--位运算)
    - [移位操作符](#移位操作符)
    - [参数传递](#参数传递)
    - [float 与 double](#float-与-double)
    - [隐式类型转换](#隐式类型转换)
    - [break， continue](#break-continue)
    - [switch](#switch)
- [面向对象](#面向对象)
    - [重载](#重载)
    - [析构](#析构)
    - [类成员初始化](#类成员初始化)
    - [访问权限](#访问权限)
    - [多态](#多态)
    - [抽象类与接口](#抽象类与接口)
    - [super](#super)
    - [重写与重载](#重写与重载)
- [内部类](#内部类)
    - [.this和.new](#this和new)
    - [方法和作用域的内部类](#方法和作用域的内部类)
    - [匿名内部类](#匿名内部类)
- [Object 通用方法](#object-通用方法)
    - [概览](#概览-1)
    - [equals()](#equals)
    - [hashCode()](#hashcode)
    - [toString()](#tostring)
    - [clone()](#clone)
- [关键字](#关键字)
    - [final](#final)
    - [static](#static)
- [反射](#反射)
- [异常](#异常)
    - [异常类型](#异常类型)
    - [抛出异常 throw, throws](#抛出异常-throw-throws)
    - [异常捕获](#异常捕获)
    - [finally块](#finally块)
    - [异常处理返回值](#异常处理返回值)
    - [异常链](#异常链)
- [泛型](#泛型)
- [注解](#注解)
- [特性](#特性)
    - [Java 各版本的新特性](#java-各版本的新特性)
    - [Java 与 C++ 的区别](#java-与-c-的区别)
    - [JRE or JDK](#jre-or-jdk)
- [参考资料](#参考资料)

<!-- /TOC -->

# 数据类型

## 基本类型

- byte/8
- char/16
- short/16
- int/32
- float/32
- long/64
- double/64
- boolean/\~

boolean 只有两个值：true、false，可以使用 1 bit 来存储，但是具体大小没有明确规定。JVM 会在编译时期将 boolean 类型的数据转换为 int，使用 1 来表示 true，0 表示 false。JVM 支持 boolean 数组，但是JVM会将boolean存为 byte 数组来实现的。

- [Primitive Data Types](https://docs.oracle.com/javase/tutorial/java/nutsandbolts/datatypes.html)
- [The Java® Virtual Machine Specification](https://docs.oracle.com/javase/specs/jvms/se8/jvms8.pdf)

## 类型初始化
对象中的基本类型会被默认初始化为0，对象引用初始化为null。
数组初始化方式同对象成员。

栈上建立的基本类型和对象引用必须显示初始化，否则在使用之时编译器报错。
总结一句话：在栈上保存的数据必须显示初始化，在队中的数据会默认初始化。

## 包装类型

基本类型都有对应的包装类型，基本类型与其对应的包装类型之间的赋值使用自动装箱与拆箱完成。

```java
Integer x = 2;     // 装箱
int y = x;         // 拆箱
```

## 缓存池

new Integer(123) 与 Integer.valueOf(123) 的区别在于：

- new Integer(123) 每次都会新建一个对象；
- Integer.valueOf(123) 会使用缓存池中的对象，多次调用会取得同一个对象的引用。

```java
Integer x = new Integer(123);
Integer y = new Integer(123);
System.out.println(x == y);    // false
Integer z = Integer.valueOf(123);
Integer k = Integer.valueOf(123);
System.out.println(z == k);   // true
```

valueOf() 方法的实现比较简单，就是先判断值是否在缓存池中，如果在的话就直接返回缓存池的内容。

```java
public static Integer valueOf(int i) {
	if (i >= IntegerCache.low && i <= IntegerCache.high)
		return IntegerCache.cache[i + (-IntegerCache.low)];
	return new Integer(i);
}
```

在 Java 8 中，Integer 缓存池的大小默认为 -128\~127。

```java
static final int low = -128;
static final int high;
static final Integer cache[];

static {
	// high value may be configured by property
	int h = 127;
	String integerCacheHighPropValue =
		sun.misc.VM.getSavedProperty("java.lang.Integer.IntegerCache.high");
	if (integerCacheHighPropValue != null) {
		try {
			int i = parseInt(integerCacheHighPropValue);
			i = Math.max(i, 127);
			// Maximum array size is Integer.MAX_VALUE
			h = Math.min(i, Integer.MAX_VALUE - (-low) -1);
		} catch( NumberFormatException nfe) {
			// If the property cannot be parsed into an int, ignore it.
		}
	}
	high = h;

	cache = new Integer[(high - low) + 1];
	int j = low;
	for(int k = 0; k < cache.length; k++)
		cache[k] = new Integer(j++);

	// range [-128, 127] must be interned (JLS7 5.1.7)
	assert IntegerCache.high >= 127;
}
```

编译器会在自动装箱过程调用 valueOf() 方法，因此多个值相同且值在缓存池范围内的 Integer 实例使用自动装箱来创建，那么就会引用相同的对象。

```java
Integer m = 123;
Integer n = 123;
System.out.println(m == n); // true
```

基本类型对应的缓冲池如下：

- boolean values true and false
- all byte values
- short values between -128 and 127
- int values between -128 and 127
- char in the range \u0000 to \u007F

在使用这些基本类型对应的包装类型时，如果该数值范围在缓冲池范围内，就可以直接使用缓冲池中的对象。

在 jdk 1.8 所有的数值类缓冲池中，Integer 的缓冲池 IntegerCache 很特殊，这个缓冲池的下界是 - 128，上界默认是 127，但是这个上界是可调的，在启动 jvm 的时候，通过 -XX:AutoBoxCacheMax=&lt;size&gt; 来指定这个缓冲池的大小，该选项在 JVM 初始化的时候会设定一个名为 java.lang.IntegerCache.high 系统属性，然后 IntegerCache 初始化的时候就会读取该系统属性来决定上界。

[StackOverflow : Differences between new Integer(123), Integer.valueOf(123) and just 123
](https://stackoverflow.com/questions/9030817/differences-between-new-integer123-integer-valueof123-and-just-123)

# String

## 概览

String 被声明为 final，因此它不可被继承。

在 Java 8 中，String 内部使用 char 数组存储数据。

```java
public final class String
	implements java.io.Serializable, Comparable<String>, CharSequence {
	/** The value is used for character storage. */
	private final char value[];
}
```

在 Java 9 之后，String 类的实现改用 byte 数组存储字符串，同时使用 `coder` 来标识使用了哪种编码。

```java
public final class String
	implements java.io.Serializable, Comparable<String>, CharSequence {
	/** The value is used for character storage. */
	private final byte[] value;

	/** The identifier of the encoding used to encode the bytes in {@code value}. */
	private final byte coder;
}
```

value 数组被声明为 final，这意味着 value 数组初始化之后就不能再引用其它数组。并且 String 内部没有改变 value 数组的方法，因此可以保证 String 不可变。

## 不可变的好处

**1. 可以缓存 hash 值** 

因为 String 的 hash 值经常被使用，例如 String 用做 HashMap 的 key。不可变的特性可以使得 hash 值也不可变，因此只需要进行一次计算。

**2. String Pool 的需要** 

如果一个 String 对象已经被创建过了，那么就会从 String Pool 中取得引用。只有 String 是不可变的，才可能使用 String Pool。

<div align="center"> <img src="pics/9112288f-23f5-4e53-b222-a46fdbca1603.png" width="300px"> </div><br>

**3. 安全性** 

String 经常作为参数，String 不可变性可以保证参数不可变。例如在作为网络连接参数的情况下如果 String 是可变的，那么在网络连接过程中，String 被改变，改变 String 对象的那一方以为现在连接的是其它主机，而实际情况却不一定是。

**4. 线程安全** 

String 不可变性天生具备线程安全，可以在多个线程中安全地使用。

[Program Creek : Why String is immutable in Java?](https://www.programcreek.com/2013/04/why-string-is-immutable-in-java/)

## String, StringBuffer and StringBuilder

**1. 可变性** 

- String 不可变
- StringBuffer 和 StringBuilder 可变

**2. 线程安全** 

- String 不可变，因此是线程安全的
- StringBuilder 不是线程安全的
- StringBuffer 是线程安全的，内部使用 synchronized 进行同步

[StackOverflow : String, StringBuffer, and StringBuilder](https://stackoverflow.com/questions/2971315/string-stringbuffer-and-stringbuilder)

## String Pool

字符串常量池（String Pool）保存着所有字符串字面量（literal strings），这些字面量在编译时期就确定。不仅如此，还可以使用 String 的 intern() 方法在运行过程中将字符串添加到 String Pool 中。

当一个字符串调用 intern() 方法时，如果 String Pool 中已经存在一个字符串和该字符串值相等（使用 equals() 方法进行确定），那么就会返回 String Pool 中字符串的引用；否则，就会在 String Pool 中添加一个新的字符串，并返回这个新字符串的引用。

下面示例中，s1 和 s2 采用 new String() 的方式新建了两个不同字符串，而 s3 和 s4 是通过 s1.intern() 方法取得一个字符串引用。intern() 首先把 s1 引用的字符串放到 String Pool 中，然后返回这个字符串引用。因此 s3 和 s4 引用的是同一个字符串。

```java
String s1 = new String("aaa");
String s2 = new String("aaa");
System.out.println(s1 == s2);           // false
String s3 = s1.intern();
String s4 = s1.intern();
System.out.println(s3 == s4);           // true
```

如果是采用 "bbb" 这种字面量的形式创建字符串，会自动地将字符串放入 String Pool 中。

```java
String s5 = "bbb";
String s6 = "bbb";
System.out.println(s5 == s6);  // true
```

在 Java 7 之前，String Pool 被放在运行时常量池中，它属于永久代。而在 Java 7，String Pool 被移到堆中。这是因为永久代的空间有限，在大量使用字符串的场景下会导致 OutOfMemoryError 错误。

- [StackOverflow : What is String interning?](https://stackoverflow.com/questions/10578984/what-is-string-interning)
- [深入解析 String#intern](https://tech.meituan.com/in_depth_understanding_string_intern.html)

## new String("abc")

使用这种方式一共会创建两个字符串对象（前提是 String Pool 中还没有 "abc" 字符串对象）。

- "abc" 属于字符串字面量，因此编译时期会在 String Pool 中创建一个字符串对象，指向这个 "abc" 字符串字面量；
- 而使用 new 的方式会在堆中创建一个字符串对象。

创建一个测试类，其 main 方法中使用这种方式来创建字符串对象。

```java
public class NewStringTest {
	public static void main(String[] args) {
		String s = new String("abc");
	}
}
```

使用 javap -verbose 进行反编译，得到以下内容：

```java
// ...
Constant pool:
// ...
   #2 = Class              #18            // java/lang/String
   #3 = String             #19            // abc
// ...
  #18 = Utf8               java/lang/String
  #19 = Utf8               abc
// ...

  public static void main(java.lang.String[]);
	descriptor: ([Ljava/lang/String;)V
	flags: ACC_PUBLIC, ACC_STATIC
	Code:
	  stack=3, locals=2, args_size=1
		 0: new           #2                  // class java/lang/String
		 3: dup
		 4: ldc           #3                  // String abc
		 6: invokespecial #4                  // Method java/lang/String."<init>":(Ljava/lang/String;)V
		 9: astore_1
// ...
```

在 Constant Pool 中，#19 存储这字符串字面量 "abc"，#3 是 String Pool 的字符串对象，它指向 #19 这个字符串字面量。在 main 方法中，0: 行使用 new #2 在堆中创建一个字符串对象，并且使用 ldc #3 将 String Pool 中的字符串对象作为 String 构造函数的参数。

以下是 String 构造函数的源码，可以看到，在将一个字符串对象作为另一个字符串对象的构造函数参数时，并不会完全复制 value 数组内容，而是都会指向同一个 value 数组。

```java
public String(String original) {
	this.value = original.value;
	this.hash = original.hash;
}
```

字符串常量北方单常量池： String s1 = "abc;
new 对象会先检查常量池，如果池子里面已经有了相同的串，则直接在堆中见一个副本对象，并返回这个对象的引用。否则会先在常量池中建一个对象，再在对重见一个副本对象，并返回堆中的引用。

String.intern()是一个Native方法，底层调用C++的 StringTable::intern 方法，源码注释：当调用 intern 方法时，如果常量池中已经该字符串，则返回池中的字符串；否则将此字符串添加到常量池中，并返回字符串的引用.

JDK7中，字符串常量池已经被转移至Java堆中，开发人员也对intern 方法做了一些修改。因为字符串常量池和new的对象都存于Java堆中，为了优化性能和减少内存开销，当调用 intern 方法时，如果常量池中已经存在该字符串，则返回池中字符串；否则直接存储堆中的引用，也就是字符串常量池中存储的是指向堆里的对象。所以结果为true。

```java
 public static void main(String[] args){
		String s1 = "abc";      //常量池
		String s2 = "abc";      //常量池中已存在，返回s1的引用
		String s3 = new String("abc");  //常量池中已存在，在堆中建立新的对象，并返回引用

		// true s1,s2都指向常量池
		System.out.println(s1==s2);

		//false s1在常量池中，s3是s1在堆中的拷贝
		System.out.println(s1==s3);


		String s4 = new String("abcd");
		String s4i = s4.intern();
		String s5 = "abcd";

		//s4在堆中，同时啥s4建立时也在常量池中建了“abcd"
		//s4i因此返回的是常量池中的“abcd"
		//false
		System.out.println(s4 == s4i);

		//s5也是常量池中的“abcd", false
		System.out.println(s4 == s5);

		//true
		System.out.println(s4i == s5);

		String s6 = new String("12") + new String("34");
		String s6i = s6.intern();
		String s7 = "1234";

		// 同s4不同，s6在常量池中没有建立“1234”
		// 因s6i是指向堆中s6i的引用
		// s7也就会指向s6, True， True, True
		System.out.println(s6 == s7);
		System.out.println(s6 == s6i);
		System.out.println(s6i == s7);
	}

```

Java String详细解释：[Java String](深入理解Java中的String.md)

# enum枚举类型

# 运算

## == 
基本类型比较值，类对象比较地址。
类对象的比较应该使用equals()方法，例如装箱类型的equals()是重写过的。没有重写过的equals()默认调用==。

装箱类型和基本类型比较会自动拆箱。

## 逻辑运算符 && 位运算

&&， ||， &， | 等，单符和双符都会产生boolean值，但是单符没有短路的作用。
单符除了用作逻辑符号之外，更常用与位运算。异或操作^没有对应的逻辑符。

## 移位操作符
<< 左移符号， >>符号右移， >>>无符号右移

## 参数传递

Java 的参数是以值传递的形式传入方法中，而不是引用传递。

以下代码中 Dog dog 的 dog 是一个指针，存储的是对象的地址。在将一个参数传入一个方法时，本质上是将对象的地址以值的方式传递到形参中。因此在方法中使指针引用其它对象，那么这两个指针此时指向的是完全不同的对象，在一方改变其所指向对象的内容时对另一方没有影响。

```java
public class Dog {

	String name;

	Dog(String name) {
		this.name = name;
	}

	String getName() {
		return this.name;
	}

	void setName(String name) {
		this.name = name;
	}

	String getObjectAddress() {
		return super.toString();
	}
}
```

```java
public class PassByValueExample {
	public static void main(String[] args) {
		Dog dog = new Dog("A");
		System.out.println(dog.getObjectAddress()); // Dog@4554617c
		func(dog);
		System.out.println(dog.getObjectAddress()); // Dog@4554617c
		System.out.println(dog.getName());          // A
	}

	private static void func(Dog dog) {
		System.out.println(dog.getObjectAddress()); // Dog@4554617c
		dog = new Dog("B");
		System.out.println(dog.getObjectAddress()); // Dog@74a14482
		System.out.println(dog.getName());          // B
	}
}
```

如果在方法中改变对象的字段值会改变原对象该字段值，因为改变的是同一个地址指向的内容。

```java
class PassByValueExample {
	public static void main(String[] args) {
		Dog dog = new Dog("A");
		func(dog);
		System.out.println(dog.getName());          // B
	}

	private static void func(Dog dog) {
		dog.setName("B");
	}
}
```

[StackOverflow: Is Java “pass-by-reference” or “pass-by-value”?](https://stackoverflow.com/questions/40480/is-java-pass-by-reference-or-pass-by-value)

## float 与 double

Java 不能隐式执行向下转型，因为这会使得精度降低。

1.1 字面量属于 double 类型，不能直接将 1.1 直接赋值给 float 变量，因为这是向下转型。

```java
// float f = 1.1;
```

1.1f 字面量才是 float 类型。

```java
float f = 1.1f;
```

## 隐式类型转换

因为字面量 1 是 int 类型，它比 short 类型精度要高，因此不能隐式地将 int 类型下转型为 short 类型。

```java
short s1 = 1;
// s1 = s1 + 1;
```

但是使用（复合赋值符） += 或者 ++ 运算符可以执行隐式类型转换。

```java
s1 += 1;
// s1++;
```

上面的语句相当于将 s1 + 1 的计算结果进行了向下转型：

```java
s1 = (short) (s1 + 1);
```

[StackOverflow : Why don't Java's +=, -=, *=, /= compound assignment operators require casting?](https://stackoverflow.com/questions/8710619/why-dont-javas-compound-assignment-operators-require-casting)

## break， continue
break和continue可以和label套用，用于跳出多重循环。但只能限制成如此使用。

## switch

switch 语句中的变量类型可以是： byte、short、int 或者 char。从 Java SE 7 开始，switch 支持字符串 String 类型了，同时 case 标签必须为字符串常量或字面量。

从 Java 7 开始，可以在 switch 条件判断语句中使用 String 对象。
Java中switch是通过String.equals 方法来比较传递值和case值，所以请确保添加 NULL 检查以避免 NullPointerException

```java
String s = "a";
switch (s) {
	case "a":
		System.out.println("aaa");
		break;
	case "b":
		System.out.println("bbb");
		break;
}
```

switch 不支持 long， float, double，是因为 switch 的设计初衷是对那些只有少数的几个值进行等值判断，如果值过于复杂，那么还是用 if 比较合适。



```java
// long x = 111;
// switch (x) { // Incompatible types. Found: 'long', required: 'char, byte, short, int, Character, Byte, Short, Integer, String, or an enum'
//     case 111:
//         System.out.println(111);
//         break;
//     case 222:
//         System.out.println(222);
//         break;
// }
```

[StackOverflow : Why can't your switch statement data type be long, Java?](https://stackoverflow.com/questions/2676210/why-cant-your-switch-statement-data-type-be-long-java)

# 面向对象

## 重载
根据方法参数列表进行区分，根据顺序区分都可以，但是不能根据返回值区分。

## 析构
finalize(), 只有在垃圾回收的时候才会执行，因此可能永远不会执行，不能依赖它进行资源回收。 垃圾回收机制，参考JVM。

## 类成员初始化

创建对象时：
静态变量(如果没有初始化过)->非静态变量->构造函数
静态变量在创建对象和被类引用的时候会进行一次初始化，也只会进行一次初始化。
初始化循序按照定义顺序进行。
使用了初始化块代码内部的变量时，代码块会被一起执行。

## 访问权限

Java 中有三个访问权限修饰符：private、protected 以及 public，如果不加访问修饰符，表示包级可见。

可以对类或类中的成员（字段以及方法）加上访问修饰符。

- 类可见表示其它类可以用这个类创建实例对象。
- 成员可见表示其它类可以用这个类的实例对象访问到该成员；

protected 用于修饰成员，表示在继承体系中成员对于子类可见，但是这个访问修饰符对于类没有意义。

设计良好的模块会隐藏所有的实现细节，把它的 API 与它的实现清晰地隔离开来。模块之间只通过它们的 API 进行通信，一个模块不需要知道其他模块的内部工作情况，这个概念被称为信息隐藏或封装。因此访问权限应当尽可能地使每个类或者成员不被外界访问。

如果子类的方法重写了父类的方法，那么子类中该方法的访问级别不允许低于父类的访问级别,即子类可以扩大访问权限，不能缩小访问权限。比如父类是public,子类只能是public, 父类是protected,则子类可以任意。这是为了确保可以使用父类实例的地方都可以使用子类实例，也就是确保满足里氏替换原则。

字段决不能是公有的，因为这么做的话就失去了对这个字段修改行为的控制，客户端可以对其随意修改。例如下面的例子中，AccessExample 拥有 id 公有字段，如果在某个时刻，我们想要使用 int 存储 id 字段，那么就需要修改所有的客户端代码。

```java
public class AccessExample {
	public String id;
}
```

可以使用公有的 getter 和 setter 方法来替换公有字段，这样的话就可以控制对字段的修改行为。

```java
public class AccessExample {

	private int id;

	public String getId() {
		return id + "";
	}

	public void setId(String id) {
		this.id = Integer.valueOf(id);
	}
}
```

但是也有例外，如果是包级私有的类或者私有的嵌套类，那么直接暴露成员不会有特别大的影响。



```java
public class AccessWithInnerClassExample {

	private class InnerClass {
		int x;
	}

	private InnerClass innerClass;

	public AccessWithInnerClassExample() {
		innerClass = new InnerClass();
	}

	public int getValue() {
		return innerClass.x;  // 直接访问
	}
}
```

除了类部类之外，其他类不能使private或protected, 因为没有意义，编译器报错。


## 多态

java的static方法是不能不重写的，因此包括构造函数在内的静态方法都是静态绑定的。同理final方法和private方法也是静态绑定。其它方法为动态绑定。

类对象的域（属性）也不具有多态性，如果子类定义了和父类同名的变量，他们是不同的。

子类的构造方法中会调用父类的构造方法，如果父类的构造方法中调用了动态绑定的方法，则调用的方法为子类重写之后的方法，需要格外注意这一点。

向上转型总是安全的，向下转型总会检查类型信息，运行时类型识别RTTI, 如果类型检查不能匹配，将会报错。

## 抽象类与接口

**1. 抽象类** 

抽象类和抽象方法都使用 abstract 关键字进行声明。如果一个类中包含抽象方法，那么这个类必须声明为抽象类。

抽象类和普通类最大的区别是，抽象类不能被实例化，需要继承抽象类才能实例化其子类。

```java
public abstract class AbstractClassExample {

	protected int x;
	private int y;

	public abstract void func1();

	public void func2() {
		System.out.println("func2");
	}
}
```

```java
public class AbstractExtendClassExample extends AbstractClassExample {
	@Override
	public void func1() {
		System.out.println("func1");
	}
}
```

```java
// AbstractClassExample ac1 = new AbstractClassExample(); // 'AbstractClassExample' is abstract; cannot be instantiated
AbstractClassExample ac2 = new AbstractExtendClassExample();
ac2.func1();
```

**2. 接口** 

接口是抽象类的延伸，在 Java 8 之前，它可以看成是一个完全抽象的类，也就是说它不能有任何的方法实现。

从 Java 8 开始，接口也可以拥有默认的方法实现，这是因为不支持默认方法的接口的维护成本太高了。在 Java 8 之前，如果一个接口想要添加新的方法，那么要修改所有实现了该接口的类。

接口的成员（字段 + 方法）默认都是 public 的，并且不允许定义为 private 或者 protected。

接口的字段默认都是 static 和 final 的。

```java
public interface InterfaceExample {

	void func1();

	default void func2(){
		System.out.println("func2");
	}

	int x = 123;
	// int y;               // Variable 'y' might not have been initialized
	public int z = 0;       // Modifier 'public' is redundant for interface fields
	// private int k = 0;   // Modifier 'private' not allowed here
	// protected int l = 0; // Modifier 'protected' not allowed here
	// private void fun3(); // Modifier 'private' not allowed here
}
```

```java
public class InterfaceImplementExample implements InterfaceExample {
	@Override
	public void func1() {
		System.out.println("func1");
	}
}
```

```java
// InterfaceExample ie1 = new InterfaceExample(); // 'InterfaceExample' is abstract; cannot be instantiated
InterfaceExample ie2 = new InterfaceImplementExample();
ie2.func1();
System.out.println(InterfaceExample.x);
```

**3. 比较** 

- 从设计层面上看，抽象类提供了一种 IS-A 关系，那么就必须满足里式替换原则，即子类对象必须能够替换掉所有父类对象。而接口更像是一种 LIKE-A 关系，它只是提供一种方法实现契约，并不要求接口和实现接口的类具有 IS-A 关系。
- 从使用上来看，一个类可以实现多个接口，但是不能继承多个抽象类。
- 接口的字段只能是 static 和 final 类型的，而抽象类的字段没有这种限制。
- 接口的成员只能是 public 的，而抽象类的成员可以有多种访问权限。

**4. 使用选择** 

使用接口：

- 需要让不相关的类都实现一个方法，例如不相关的类都可以实现 Compareable 接口中的 compareTo() 方法；
- 需要使用多重继承。

使用抽象类：

- 需要在几个相关的类中共享代码。
- 需要能控制继承来的成员的访问权限，而不是都为 public。
- 需要继承非静态和非常量字段。

在很多情况下，接口优先于抽象类。因为接口没有抽象类严格的类层次结构要求，可以灵活地为一个类添加行为。并且从 Java 8 开始，接口也可以有默认的方法实现，使得修改接口的成本也变的很低。

- [Abstract Methods and Classes](https://docs.oracle.com/javase/tutorial/java/IandI/abstract.html)
- [深入理解 abstract class 和 interface](https://www.ibm.com/developerworks/cn/java/l-javainterface-abstract/)
- [When to Use Abstract Class and Interface](https://dzone.com/articles/when-to-use-abstract-class-and-intreface)


## super

- 访问父类的构造函数：可以使用 super() 函数访问父类的构造函数，从而委托父类完成一些初始化的工作。
- 访问父类的成员：如果子类重写了父类的某个方法，可以通过使用 super 关键字来引用父类的方法实现。

```java
public class SuperExample {

	protected int x;
	protected int y;

	public SuperExample(int x, int y) {
		this.x = x;
		this.y = y;
	}

	public void func() {
		System.out.println("SuperExample.func()");
	}
}
```

```java
public class SuperExtendExample extends SuperExample {

	private int z;

	public SuperExtendExample(int x, int y, int z) {
		super(x, y);
		this.z = z;
	}

	@Override
	public void func() {
		super.func();
		System.out.println("SuperExtendExample.func()");
	}
}
```

```java
SuperExample e = new SuperExtendExample(1, 2, 3);
e.func();
```

```html
SuperExample.func()
SuperExtendExample.func()
```

[Using the Keyword super](https://docs.oracle.com/javase/tutorial/java/IandI/super.html)

## 重写与重载

**1. 重写（Override）** 

存在于继承体系中，指子类实现了一个与父类在方法声明上完全相同的一个方法。

为了满足里式替换原则，重写有以下三个限制：

- 子类方法的访问权限必须大于等于父类方法；
- 子类方法的返回类型必须是父类方法返回类型或为其子类型。
- 子类方法抛出的异常类型必须是父类抛出异常类型或为其子类型。

使用 @Override 注解，可以让编译器帮忙检查是否满足上面的三个限制条件。

下面的示例中，SubClass 为 SuperClass 的子类，SubClass 重写了 SuperClass 的 func() 方法。其中：

- 子类方法访问权限为 public，大于父类的 protected。
- 子类的返回类型为 ArrayList<Integer>，是父类返回类型 List<Integer> 的子类。
- 子类抛出的异常类型为 Exception，是父类抛出异常 Throwable 的子类。
- 子类重写方法使用 @Override 注解，从而让编译器自动检查是否满足限制条件。

```java
class SuperClass {
	protected List<Integer> func() throws Throwable {
		return new ArrayList<>();
	}
}

class SubClass extends SuperClass {
	@Override
	public ArrayList<Integer> func() throws Exception {
		return new ArrayList<>();
	}
}
```

在调用一个方法时，先从本类中查找看是否有对应的方法，如果没有查找到再到父类中查看，看是否有继承来的方法。否则就要对参数进行转型，转成父类之后看是否有对应的方法。总的来说，方法调用的优先级为：

- this.func(this)
- super.func(this)
- this.func(super)
- super.func(super)


```java
/*
	A
	|
	B
	|
	C
	|
	D
 */


class A {

	public void show(A obj) {
		System.out.println("A.show(A)");
	}

	public void show(C obj) {
		System.out.println("A.show(C)");
	}
}

class B extends A {

	@Override
	public void show(A obj) {
		System.out.println("B.show(A)");
	}
}

class C extends B {
}

class D extends C {
}
```

```java
public static void main(String[] args) {

	A a = new A();
	B b = new B();
	C c = new C();
	D d = new D();

	// 在 A 中存在 show(A obj)，直接调用
	a.show(a); // A.show(A)
	// 在 A 中不存在 show(B obj)，将 B 转型成其父类 A
	a.show(b); // A.show(A)
	// 在 B 中存在从 A 继承来的 show(C obj)，直接调用
	b.show(c); // A.show(C)
	// 在 B 中不存在 show(D obj)，但是存在从 A 继承来的 show(C obj)，将 D 转型成其父类 C
	b.show(d); // A.show(C)

	// 引用的还是 B 对象，所以 ba 和 b 的调用结果一样
	A ba = new B();
	ba.show(c); // A.show(C)
	ba.show(d); // A.show(C)
}
```

**2. 重载（Overload）** 

存在于同一个类中，指一个方法与已经存在的方法名称上相同，但是参数类型、个数、顺序至少有一个不同。

应该注意的是，返回值不同，其它都相同不算是重载。

# 内部类
一个类的定义放到另一个类中

```java

public class Outer {

	int field = 100;

	public class Inner{
		public int value = 100;
		public Inner(){
			value = field;
			value = Outer.this.field;
		}
	}

	public Inner getInner(){
		return new Inner();
	}

	static class Sinner{
		public int value = 100;
	}

	public Sinner getSinner(){
		return new Sinner();
	}

	public static void main(String[] args){
		Outer out = new Outer();
		Inner inner0 = out.new Inner();
		Inner inner1 = out.getInner();

		Sinner sinner0 = new Outer.Sinner();
		Sinner sinner1 = out.getSinner();

	}
}

```

静态内部类通过类访问创建，非静态内部类必须有关联的对象来创建。当然静态类也可以由对象来创建，但是使用类来创建同样的。

内部类有着外部对象的所有访问权限。

## .this和.new
.this用于内部类访问外部类的对象
.new用于外部类的对象直接创建内部类对象(非静态内部类必须有对应的外部类对象)。如以上代码所示

## 方法和作用域的内部类
除了访问范围之外和普通类没有区别

## 匿名内部类
匿名定义并产生一个类对象。

```java

interface Runner{
	String getValue();
}

class Base{
	String name = "Base";

	public Runner getRunner(){
		return new Runner() {
			String name = Base.this.name;
			@Override
			public String getValue() {
				return name;
			}
		};
	}
}

```

内部类的更详细介绍: [Java内部类](Java内部类.md)


# Object 通用方法

## 概览

```java

public native int hashCode()

public boolean equals(Object obj)

protected native Object clone() throws CloneNotSupportedException

public String toString()

public final native Class<?> getClass()

protected void finalize() throws Throwable {}

public final native void notify()

public final native void notifyAll()

public final native void wait(long timeout) throws InterruptedException

public final void wait(long timeout, int nanos) throws InterruptedException

public final void wait() throws InterruptedException
```

## equals()

**1. 等价关系** 

Ⅰ 自反性

```java
x.equals(x); // true
```

Ⅱ 对称性

```java
x.equals(y) == y.equals(x); // true
```

Ⅲ 传递性

```java
if (x.equals(y) && y.equals(z))
	x.equals(z); // true;
```

Ⅳ 一致性

多次调用 equals() 方法结果不变

```java
x.equals(y) == x.equals(y); // true
```

Ⅴ 与 null 的比较

对任何不是 null 的对象 x 调用 x.equals(null) 结果都为 false

```java
x.equals(null); // false;
```

**2. 等价与相等** 

- 对于基本类型，== 判断两个值是否相等，基本类型没有 equals() 方法。
- 对于引用类型，== 判断两个变量是否引用同一个对象，而 equals() 判断引用的对象是否等价。

```java
Integer x = new Integer(1);
Integer y = new Integer(1);
System.out.println(x.equals(y)); // true
System.out.println(x == y);      // false
```

**3. 实现** 

- 检查是否为同一个对象的引用，如果是直接返回 true；
- 检查是否是同一个类型，如果不是，直接返回 false；
- 将 Object 对象进行转型；
- 判断每个关键域是否相等。

```java
public class EqualExample {

	private int x;
	private int y;
	private int z;

	public EqualExample(int x, int y, int z) {
		this.x = x;
		this.y = y;
		this.z = z;
	}

	@Override
	public boolean equals(Object o) {
		if (this == o) return true;
		if (o == null || getClass() != o.getClass()) return false;

		EqualExample that = (EqualExample) o;

		if (x != that.x) return false;
		if (y != that.y) return false;
		return z == that.z;
	}
}
```

## hashCode()

hashCode() 返回散列值，而 equals() 是用来判断两个对象是否等价。等价的两个对象散列值一定相同，但是散列值相同的两个对象不一定等价。

在覆盖 equals() 方法时应当总是覆盖 hashCode() 方法，保证等价的两个对象散列值也相等。

下面的代码中，新建了两个等价的对象，并将它们添加到 HashSet 中。我们希望将这两个对象当成一样的，只在集合中添加一个对象，但是因为 EqualExample 没有实现 hasCode() 方法，因此这两个对象的散列值是不同的，最终导致集合添加了两个等价的对象。

```java
EqualExample e1 = new EqualExample(1, 1, 1);
EqualExample e2 = new EqualExample(1, 1, 1);
System.out.println(e1.equals(e2)); // true
HashSet<EqualExample> set = new HashSet<>();
set.add(e1);
set.add(e2);
System.out.println(set.size());   // 2
```

理想的散列函数应当具有均匀性，即不相等的对象应当均匀分布到所有可能的散列值上。这就要求了散列函数要把所有域的值都考虑进来。可以将每个域都当成 R 进制的某一位，然后组成一个 R 进制的整数。R 一般取 31，因为它是一个奇素数，如果是偶数的话，当出现乘法溢出，信息就会丢失，因为与 2 相乘相当于向左移一位。

一个数与 31 相乘可以转换成移位和减法：`31*x == (x<<5)-x`，编译器会自动进行这个优化。

```java
@Override
public int hashCode() {
	int result = 17;
	result = 31 * result + x;
	result = 31 * result + y;
	result = 31 * result + z;
	return result;
}
```

## toString()

默认返回 ToStringExample@4554617c 这种形式，其中 @ 后面的数值为散列码的无符号十六进制表示。

```java
public class ToStringExample {

	private int number;

	public ToStringExample(int number) {
		this.number = number;
	}
}
```

```java
ToStringExample example = new ToStringExample(123);
System.out.println(example.toString());
```

```html
ToStringExample@4554617c
```

## clone()

**1. cloneable** 

clone() 是 Object 的 protected 方法，它不是 public，一个类不显式去重写 clone()，其它类就不能直接去调用该类实例的 clone() 方法。

```java
public class CloneExample {
	private int a;
	private int b;
}
```

```java
CloneExample e1 = new CloneExample();
// CloneExample e2 = e1.clone(); // 'clone()' has protected access in 'java.lang.Object'
```

重写 clone() 得到以下实现：

```java
public class CloneExample {
	private int a;
	private int b;

	@Override
	public CloneExample clone() throws CloneNotSupportedException {
		return (CloneExample)super.clone();
	}
}
```

```java
CloneExample e1 = new CloneExample();
try {
	CloneExample e2 = e1.clone();
} catch (CloneNotSupportedException e) {
	e.printStackTrace();
}
```

```html
java.lang.CloneNotSupportedException: CloneExample
```

以上抛出了 CloneNotSupportedException，这是因为 CloneExample 没有实现 Cloneable 接口。

应该注意的是，clone() 方法并不是 Cloneable 接口的方法，而是 Object 的一个 protected 方法。Cloneable 接口只是规定，如果一个类没有实现 Cloneable 接口又调用了 clone() 方法，就会抛出 CloneNotSupportedException。

```java
public class CloneExample implements Cloneable {
	private int a;
	private int b;

	@Override
	public Object clone() throws CloneNotSupportedException {
		return super.clone();
	}
}
```

**2. 浅拷贝** 

拷贝对象和原始对象的引用类型引用同一个对象。

```java
public class ShallowCloneExample implements Cloneable {

	private int[] arr;

	public ShallowCloneExample() {
		arr = new int[10];
		for (int i = 0; i < arr.length; i++) {
			arr[i] = i;
		}
	}

	public void set(int index, int value) {
		arr[index] = value;
	}

	public int get(int index) {
		return arr[index];
	}

	@Override
	protected ShallowCloneExample clone() throws CloneNotSupportedException {
		return (ShallowCloneExample) super.clone();
	}
}
```

```java
ShallowCloneExample e1 = new ShallowCloneExample();
ShallowCloneExample e2 = null;
try {
	e2 = e1.clone();
} catch (CloneNotSupportedException e) {
	e.printStackTrace();
}
e1.set(2, 222);
System.out.println(e2.get(2)); // 222
```

**3. 深拷贝** 

拷贝对象和原始对象的引用类型引用不同对象。

```java
public class DeepCloneExample implements Cloneable {

	private int[] arr;

	public DeepCloneExample() {
		arr = new int[10];
		for (int i = 0; i < arr.length; i++) {
			arr[i] = i;
		}
	}

	public void set(int index, int value) {
		arr[index] = value;
	}

	public int get(int index) {
		return arr[index];
	}

	@Override
	protected DeepCloneExample clone() throws CloneNotSupportedException {
		DeepCloneExample result = (DeepCloneExample) super.clone();
		result.arr = new int[arr.length];
		for (int i = 0; i < arr.length; i++) {
			result.arr[i] = arr[i];
		}
		return result;
	}
}
```

```java
DeepCloneExample e1 = new DeepCloneExample();
DeepCloneExample e2 = null;
try {
	e2 = e1.clone();
} catch (CloneNotSupportedException e) {
	e.printStackTrace();
}
e1.set(2, 222);
System.out.println(e2.get(2)); // 2
```

**4. clone() 的替代方案** 

使用 clone() 方法来拷贝一个对象即复杂又有风险，它会抛出异常，并且还需要类型转换。Effective Java 书上讲到，最好不要去使用 clone()，可以使用拷贝构造函数或者拷贝工厂来拷贝一个对象。

```java
public class CloneConstructorExample {

	private int[] arr;

	public CloneConstructorExample() {
		arr = new int[10];
		for (int i = 0; i < arr.length; i++) {
			arr[i] = i;
		}
	}

	public CloneConstructorExample(CloneConstructorExample original) {
		arr = new int[original.arr.length];
		for (int i = 0; i < original.arr.length; i++) {
			arr[i] = original.arr[i];
		}
	}

	public void set(int index, int value) {
		arr[index] = value;
	}

	public int get(int index) {
		return arr[index];
	}
}
```

```java
CloneConstructorExample e1 = new CloneConstructorExample();
CloneConstructorExample e2 = new CloneConstructorExample(e1);
e1.set(2, 222);
System.out.println(e2.get(2)); // 2
```

# 关键字

## final

**1. 数据** 

声明数据为常量，可以是编译时常量，也可以是在运行时被初始化后不能被改变的常量。

- 对于基本类型，final 使数值不变；
- 对于引用类型，final 使引用不变，也就不能引用其它对象，但是被引用的对象本身是可以修改的。

```java
final int x = 1;
// x = 2;  // cannot assign value to final variable 'x'
final A y = new A();
y.a = 1;
```

final必须在定义的时候被初始化，或者在构造函数中被初始化(此时定义时为空白final)，否则编译器报错。 

**2. 方法** 

声明方法不能被子类重写。

private 方法隐式地被指定为 final，如果在子类中定义的方法和基类中的一个 private 方法签名相同，此时子类的方法不是重写基类方法，而是在子类中定义了一个新的方法。

**3. 类** 

声明类不允许被继承。

## static

**1. 静态变量** 

- 静态变量：又称为类变量，也就是说这个变量属于类的，类所有的实例都共享静态变量，可以直接通过类名来访问它。静态变量在内存中只存在一份。
- 实例变量：每创建一个实例就会产生一个实例变量，它与该实例同生共死。

```java
public class A {

	private int x;         // 实例变量
	private static int y;  // 静态变量

	public static void main(String[] args) {
		// int x = A.x;  // Non-static field 'x' cannot be referenced from a static context
		A a = new A();
		int x = a.x;
		int y = A.y;
	}
}
```

**2. 静态方法** 

静态方法在类加载的时候就存在了，它不依赖于任何实例。所以静态方法必须有实现，也就是说它不能是抽象方法。

```java
public abstract class A {
	public static void func1(){
	}
	// public abstract static void func2();  // Illegal combination of modifiers: 'abstract' and 'static'
}
```

只能访问所属类的静态字段和静态方法，方法中不能有 this 和 super 关键字。

```java
public class A {

	private static int x;
	private int y;

	public static void func1(){
		int a = x;
		// int b = y;  // Non-static field 'y' cannot be referenced from a static context
		// int b = this.y;     // 'A.this' cannot be referenced from a static context
	}
}
```

**3. 静态语句块** 

静态语句块在类初始化时运行一次。

```java
public class A {
	static {
		System.out.println("123");
	}

	public static void main(String[] args) {
		A a1 = new A();
		A a2 = new A();
	}
}
```

```html
123
```

**4. 静态内部类** 

非静态内部类依赖于外部类的实例，而静态内部类不需要。

```java
public class OuterClass {

	class InnerClass {
	}

	static class StaticInnerClass {
	}

	public static void main(String[] args) {
		// InnerClass innerClass = new InnerClass(); // 'OuterClass.this' cannot be referenced from a static context
		OuterClass outerClass = new OuterClass();
		InnerClass innerClass = outerClass.new InnerClass();
		StaticInnerClass staticInnerClass = new StaticInnerClass();
	}
}
```

静态内部类不能访问外部类的非静态的变量和方法。

**5. 静态导包** 

在使用静态变量和方法时不用再指明 ClassName，从而简化代码，但可读性大大降低。

```java
import static com.xxx.ClassName.*
```

**6. 初始化顺序** 

静态变量和静态语句块优先于实例变量和普通语句块，静态变量和静态语句块的初始化顺序取决于它们在代码中的顺序。

```java
public static String staticField = "静态变量";
```

```java
static {
	System.out.println("静态语句块");
}
```

```java
public String field = "实例变量";
```

```java
{
	System.out.println("普通语句块");
}
```

最后才是构造函数的初始化。

```java
public InitialOrderTest() {
	System.out.println("构造函数");
}
```

存在继承的情况下，初始化顺序为：

- 父类（静态变量、静态语句块）
- 子类（静态变量、静态语句块）
- 父类（实例变量、普通语句块）
- 父类（构造函数）
- 子类（实例变量、普通语句块）
- 子类（构造函数）


# 反射

每个类都有一个  **Class**  对象，包含了与类有关的信息。当编译一个新类时，会产生一个同名的 .class 文件，该文件内容保存着 Class 对象。
接口，基本类型，类都有Class对象，基本类型的包装类型有一个TYPE字段对应基本类型的.class:

* int.class == Integer.TYPE, int.class != Integer.class;

类加载相当于 Class 对象的加载，类在第一次使用时才动态加载到 JVM 中。也可以使用 `Class.forName("com.mysql.jdbc.Driver")` 这种方式来控制类的加载，该方法会返回一个 Class 对象。

反射可以提供运行时的类信息，并且这个类可以在运行时才加载进来，甚至在编译时期该类的 .class 不存在也可以加载进来。

Class 和 java.lang.reflect 一起对反射提供了支持，java.lang.reflect 类库主要包含了以下三个类：

-  **Field** ：可以使用 get() 和 set() 方法读取和修改 Field 对象关联的字段；
-  **Method** ：可以使用 invoke() 方法调用与 Method 对象关联的方法；
-  **Constructor** ：可以用 Constructor 创建新的对象。

**反射的优点：** 

*    **可扩展性**  ：应用程序可以利用全限定名创建可扩展对象的实例，来使用来自外部的用户自定义类。
*    **类浏览器和可视化开发环境**  ：一个类浏览器需要可以枚举类的成员。可视化开发环境（如 IDE）可以从利用反射中可用的类型信息中受益，以帮助程序员编写正确的代码。
*    **调试器和测试工具**  ： 调试器需要能够检查一个类里的私有成员。测试工具可以利用反射来自动地调用类里定义的可被发现的 API 定义，以确保一组测试中有较高的代码覆盖率。

**反射的缺点：** 

尽管反射非常强大，但也不能滥用。如果一个功能可以不用反射完成，那么最好就不用。在我们使用反射技术时，下面几条内容应该牢记于心。

*    **性能开销**  ：反射涉及了动态类型的解析，所以 JVM 无法对这些代码进行优化。因此，反射操作的效率要比那些非反射操作低得多。我们应该避免在经常被执行的代码或对性能要求很高的程序中使用反射。

*    **安全限制**  ：使用反射技术要求程序必须在一个没有安全限制的环境中运行。如果一个程序必须在有安全限制的环境中运行，如 Applet，那么这就是个问题了。

*    **内部暴露**  ：由于反射允许代码执行一些在正常情况下不被允许的操作（比如访问私有的属性和方法），所以使用反射可能会导致意料之外的副作用，这可能导致代码功能失调并破坏可移植性。反射代码破坏了抽象性，因此当平台发生改变的时候，代码的行为就有可能也随着变化。


- [Trail: The Reflection API](https://docs.oracle.com/javase/tutorial/reflect/index.html)
- [深入解析 Java 反射（1）- 基础](http://www.sczyh30.com/posts/Java/java-reflection-1/)

# 异常

## 异常类型

Throwable 可以用来表示任何可以作为异常抛出的类，分为两种： **Error**  和 **Exception**。其中 Error 用来表示 JVM 无法处理的错误，Exception 分为两种：

-  **受检异常** ：需要用 try...catch... 语句捕获并进行处理，并且可以从异常中恢复；
-  **非受检异常** ：是程序运行时错误，例如除 0 会引发 Arithmetic Exception，此时程序崩溃并且无法恢复。

Error（错误）:是程序无法处理的错误，示运行应用程序中较严重问题。大多数错误与代码编写者执行的操作无关，而表示代码运行时 JVM（Java 虚拟机）出现的问题。例如，Java虚拟机运行错误（Virtual MachineError），当 JVM 不再有继续执行操作所需的内存资源时，将出现 OutOfMemoryError。这些异常发生时，Java虚拟机（JVM）一般会选择线程终止。

Exception（异常）:是程序本身可以处理的异常。Exception 类有一个重要的子类 RuntimeException。RuntimeException 异常由Java虚拟机抛出。NullPointerException（要访问的变量没有引用任何对象时，抛出该异常）、ArithmeticException（算术运算异常，一个整数除以0时，抛出该异常）和 ArrayIndexOutOfBoundsException （下标越界异常）。

注意：异常和错误的区别：异常能被程序本身可以处理，错误是无法处理。

Error和Exception的区别：Error通常是灾难性的致命的错误，是程序无法控制和处理的，当出现这些异常时，Java虚拟机（JVM）一般会选择终止线程；Exception通常情况下是可以被程序处理的，并且在程序中应该尽可能的去处理这些异常。

不受检查异常：包括RuntimeException及其子类和Error。

## 抛出异常 throw, throws

我们还可以用throw语句抛出明确的异常。Throw的语法形式如下： throw new Exception();
如果一个方法可以导致一个异常但不处理它，它必须指定这种行为以使方法的调用者可以保护它们自己而不发生异常。要做到这点，我们可以在方法声明中包含一个throws子句。一个throws子句列举了一个方法可能引发的所有异常类型。这对于除了Error或RuntimeException及它们子类以外类型的所有异常是必要的。一个方法可以引发的所有其他类型的异常必须在throws子句中声明，否则会导致编译错误。

Throws抛出异常的规则：

- 如果是不受检查异常（unchecked exception），即Error、RuntimeException或它们的- 子类，那么可以不使用throws关键字来声明要抛出的异常，编译仍能顺利通过，但在运行时- 会被系统抛出。
- 必须声明方法可抛出的任何检查异常（checked exception）。即如果一个方法可能出现受- 可查异常，要么用try-catch语句捕获，要么用throws子句声明将它抛出，否则会导致编译- 错误
- 仅当抛出了异常，该方法的调用者才必须处理或者重新抛出该异常。当方法的调用者无力处- 理该异常的时候，应该继续抛出，而不是囫囵吞枣。
- 调用方法必须遵循任何可查异常的处理和声明规则。若覆盖一个方法，则不能声明与覆盖方- 法不同的异常。声明的任何异常必须是被覆盖方法所声明异常的同类或子类。


## 异常捕获
抛出异常后，会有几件事随之发生。首先，是像创建普通的java对象一样将使用new在堆上创建一个异常对象；然后，当前的执行路径（已经无法继续下去了）被终止，并且从当前环境中弹出对异常对象的引用。此时，异常处理机制接管程序，并开始寻找一个恰当的地方继续执行程序，这个恰当的地方就是异常处理程序或者异常处理器，它的任务是将程序从错误状态中恢复，以使程序要么换一种方式运行，要么继续运行下去

- **try 块：**用于捕获异常。其后可接零个或多个catch块，如果没有catch块，则必须跟一个finally块。
- **catch 块：**用于处理try捕获到的异常。
- **finally 块：**无论是否捕获或处理异常，finally块里的语句都会被执行。当在try块或catch块中遇到return语句时，finally语句块将在方法返回之前被执行。

## finally块
在以下4种特殊情况下，finally块不会被执行：

- 在finally语句块第一行发生了异常。 因为在其他行，finally块还是会得到执行
- 在前面的代码中用了System.exit(int)已退出程序。 exit是带参函数 ；若该语句在常语句之后，finally会执行
- 程序所在的线程死亡。
- 关闭CPU。

## 异常处理返回值

如果try语句里有return，返回的是try语句块中变量值。 详细执行过程如下：

	如果有返回值，就把返回值保存到局部变量中；
	执行jsr指令跳到finally语句里执行；
	执行完finally语句后，返回之前保存在局部变量表里的值。
	如果try，finally语句里均有return，忽略try的return，而使用finally的return.

注意：在finally中改变返回值的做法是不好的，因为如果存在finally代码块，try中的return语句不会立马返回调用者，而是记录下返回值待finally代码块执行完毕之后再向调用者返回其值，然后如果在finally中修改了返回值，就会返回修改后的值。显然，在finally中返回或者修改返回值会对程序造成很大的困扰，C#中直接用编译错误的方式来阻止程序员干这种龌龊的事情，Java中也可以通过提升编译器的语法检查级别来产生警告或错误，Eclipse中可以在如图所示的地方进行设置，强烈建议将此项设置为编译错误。




<div align="center"> <img src="pics/PPjwP.png" width="600"/> </div><br>

- [Java 入门之异常处理](https://www.tianmaying.com/tutorial/Java-Exception)
- [Java 异常的面试问题及答案](https://www.journaldev.com/2167/java-exception-interview-questions-and-answers#java-7-arm-multi-catch)

## 异常链
Java异常的机制，从底层将异常信息传递到上层，调用 initCause()加入信息，上传通过递归调用getCause()就能从上到下查看异常信息。



# 泛型

```java
public class Box<T> {
	// T stands for "Type"
	private T t;
	public void set(T t) { this.t = t; }
	public T get() { return t; }
}
```

泛型也可以用于方法。

[泛型](Java-泛型.md)


- [Java 泛型详解](http://www.importnew.com/24029.html)
- [10 道 Java 泛型面试题](https://cloud.tencent.com/developer/article/1033693)

# 注解

Java 注解是附加在代码中的一些元信息，用于一些工具在编译、运行时进行解析和使用，起到说明、配置的功能。注解不会也不能影响代码的实际逻辑，仅仅起到辅助性的作用。

[注解 Annotation 实现原理与自定义注解例子](https://www.cnblogs.com/acm-bingzi/p/javaAnnotation.html)

# 特性

## Java 各版本的新特性

**New highlights in Java SE 8** 

1. Lambda Expressions
2. Pipelines and Streams
3. Date and Time API
4. Default Methods
5. Type Annotations
6. Nashhorn JavaScript Engine
7. Concurrent Accumulators
8. Parallel operations
9. PermGen Error Removed

**New highlights in Java SE 7** 

1. Strings in Switch Statement
2. Type Inference for Generic Instance Creation
3. Multiple Exception Handling
4. Support for Dynamic Languages
5. Try with Resources
6. Java nio Package
7. Binary Literals, Underscore in literals
8. Diamond Syntax

- [Difference between Java 1.8 and Java 1.7?](http://www.selfgrowth.com/articles/difference-between-java-18-and-java-17)
- [Java 8 特性](http://www.importnew.com/19345.html)

## Java 与 C++ 的区别

- Java 是纯粹的面向对象语言，所有的对象都继承自 java.lang.Object，C++ 为了兼容 C 即支持面向对象也支持面向过程。
- Java 通过虚拟机从而实现跨平台特性，但是 C++ 依赖于特定的平台。
- Java 没有指针，它的引用可以理解为安全指针，而 C++ 具有和 C 一样的指针。
- Java 支持自动垃圾回收，而 C++ 需要手动回收。
- Java 不支持多重继承，只能通过实现多个接口来达到相同目的，而 C++ 支持多重继承。
- Java 不支持操作符重载，虽然可以对两个 String 对象执行加法运算，但是这是语言内置支持的操作，不属于操作符重载，而 C++ 可以。
- Java 的 goto 是保留字，但是不可用，C++ 可以使用 goto。
- Java 不支持条件编译，C++ 通过 #ifdef #ifndef 等预处理命令从而实现条件编译。

[What are the main differences between Java and C++?](http://cs-fundamentals.com/tech-interview/java/differences-between-java-and-cpp.php)

## JRE or JDK

- JRE is the JVM program, Java application need to run on JRE.
- JDK is a superset of JRE, JRE + tools for developing java programs. e.g, it provides the compiler "javac"

# 参考资料

- Eckel B. Java 编程思想[M]. 机械工业出版社, 2002.
- Bloch J. Effective java[M]. Addison-Wesley Professional, 2017.




</br><div align="center">💡 </br></br> 更多精彩内容将发布在公众号 **CyC2018**，公众号提供了该项目的离线阅读版本，后台回复"下载" 即可领取。也提供了一份技术面试复习思维导图，不仅系统整理了面试知识点，而且标注了各个知识点的重要程度，从而帮你理清多而杂的面试知识点，后台回复"资料" 即可领取。我基本是按照这个思维导图来进行复习的，对我拿到了 BAT 头条等 Offer 起到很大的帮助。你们完全可以和我一样根据思维导图上列的知识点来进行复习，就不用看很多不重要的内容，也可以知道哪些内容很重要从而多安排一些复习时间。</div></br>
<div align="center"><img width="180px" src="https://cyc-1256109796.cos.ap-guangzhou.myqcloud.com/%E5%85%AC%E4%BC%97%E5%8F%B7.jpg"></img></div>

