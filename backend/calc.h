class Calc{
    static int m_acc;
    public:
    static void add(int num);
    static void sub(int num);
    static void mul(int num);
    static void div(int num);
    static void setAcc(int num);

    static int addLocal(int a, int b);
    static int subLocal(int a, int b);
    static int mulLocal(int a, int b);
    static int divLocal(int a, int b);

    static int getAcc();
};