#include <cstdio>
#include <cstdlib>
#include <vector>
#include <fstream>
#include <iostream>
#include <cmath>
using namespace std;

struct trainData//一条训练数据
{
    vector<int> property;//属性
    int num_of_property;
    int label;//类别
    trainData(int num_of_pro)
    {
        num_of_property = num_of_pro;
        property.resize(num_of_pro);
    }
};

float Ent(vector<trainData> &trainDataSet, int num_of_trainData,int maxlabel);//计算信息熵
float Gini(vector<trainData> &trainDataSet, int num_of_trainData,int maxlabel);//计算基尼指数
float Ent_A(vector<trainData> &trainDataSet,int num_of_trainData,int maxlabel,int A);//计算被A分类后的信息熵
float Gini_A(vector<trainData> &trainDataSet,int num_of_trainData,int maxlabel,int A);//计算被A属性划分后的基尼指数

struct decisionTreeNode//决策树节点
{
    int property;//划分属性
    int return_label;//叶节点的类别
    decisionTreeNode* lc;//左孩子
    decisionTreeNode* rc;//右孩子
    decisionTreeNode* parent;//父节点
    decisionTreeNode(decisionTreeNode* pa=NULL)
    {
        lc = NULL;
        rc = NULL;
        parent =  pa;
    }
    bool isLeaf()//判断是否为叶节点，如果为叶节点，data为返回的类别
    {return lc == NULL && rc == NULL;}
    bool check_if_used(int A)//判断A属性是否被祖先使用过
    {
        decisionTreeNode* p = this->parent;
        while(p != NULL)
        {
            if(p->property == A)
            { return true; }
            p = p->parent;
        }
        return false;
    }
    void classify_ID3(vector<trainData> &trainDataSet, int num_of_trainData, int num_of_property, int maxlabel)//ID3决定该节点的划分属性，或者决定为叶节点
    {
        float ent = Ent(trainDataSet, num_of_trainData, maxlabel);//计算信息熵
        float Gain[num_of_property];//每个属性的信息增益
        for(int i = 0; i < num_of_property; i++)
        {
            if(check_if_used(i))
                Gain[i] = 0; 
            else
                Gain[i] = ent - Ent_A(trainDataSet, num_of_trainData, maxlabel, i);
        }
        float maxGain = 0;
        property = -1;
        for(int i = 0; i < num_of_property; i++)
        {
            if(Gain[i] > maxGain)
            {
                maxGain = Gain[i];
                property = i;
            }
        }
        if(maxGain == 0)//如果最大信息增益为0，说明该节点为叶节点，返回数据及类别中较多的那个
        {
            int num_of_label[maxlabel];
            for(int i = 0; i < maxlabel; i++)
            {
                num_of_label[i] = 0;
            }
            for(int i = 0; i < num_of_trainData; i++)
            {
                num_of_label[trainDataSet[i].label]++;
            }
            int maxnum = 0;
            return_label = -1;
            for(int i = 0; i < maxlabel; i++)
            {
                if(num_of_label[i] >= maxnum)
                {
                    maxnum = num_of_label[i];
                    return_label = i;
                }
            }
            return;
        }
        lc = new decisionTreeNode(this);
        rc = new decisionTreeNode(this);
        vector<trainData> trainDataSet0 ;//将数据集划分为两个子集
        vector<trainData> trainDataSet1 ;
        int num_of_trainDataSet0 = 0;
        int num_of_trainDataSet1 = 0;
        for(int i = 0; i < num_of_trainData; i++)
        {
            if(trainDataSet[i].property[property] == 0)
            {
                trainDataSet0.push_back(trainDataSet[i]);
                num_of_trainDataSet0++;
            }
            else
            {
                trainDataSet1.push_back(trainDataSet[i]);
                num_of_trainDataSet1++;
            }
        }
        lc->classify_ID3(trainDataSet0, num_of_trainDataSet0, num_of_property, maxlabel);//递归划分
        rc->classify_ID3(trainDataSet1, num_of_trainDataSet1, num_of_property, maxlabel);
    }
    void classify_CART(vector<trainData> &trainDataSet, int num_of_trainData, int num_of_property, int maxlabel)//CART决定该节点的划分属性，或者决定为叶节点
    {
        float gini = Gini(trainDataSet, num_of_trainData, maxlabel);//计算基尼指数
        float Gain[num_of_property];//每个属性的基尼指数增益
        for(int i = 0; i < num_of_property; i++)
        {
            if(check_if_used(i))
             Gain[i] = 0; 
            else
             Gain[i] = gini - Gini_A(trainDataSet, num_of_trainData, maxlabel, i);
        }
        float maxGain = 0;
        property = -1;
        for(int i = 0; i < num_of_property; i++)
        {
            if(Gain[i] > maxGain)
            {
                maxGain = Gain[i];
                property = i;
            }
        }
        if(maxGain == 0)//如果基尼指数增益为0，说明该节点为叶节点，返回数据及类别中较多的那个
        {
            int num_of_label[maxlabel];
            for(int i = 0; i < maxlabel; i++)
            {
                num_of_label[i] = 0;
            }
            for(int i = 0; i < num_of_trainData; i++)
            {
                num_of_label[trainDataSet[i].label]++;
            }
            int maxnum = 0;
            return_label = -1;
            for(int i = 0; i < maxlabel; i++)
            {
                if(num_of_label[i] >= maxnum)
                {
                    maxnum = num_of_label[i];
                    return_label = i;
                }
            }
            return;
        }
        lc = new decisionTreeNode(this);
        rc = new decisionTreeNode(this);
        vector<trainData> trainDataSet0 ;//将数据集划分为两个子集
        vector<trainData> trainDataSet1 ;
        int num_of_trainDataSet0 = 0;
        int num_of_trainDataSet1 = 0;
        for(int i = 0; i < num_of_trainData; i++)
        {
            if(trainDataSet[i].property[property] == 0)
            {
                trainDataSet0.push_back(trainDataSet[i]);
                num_of_trainDataSet0++;
            }
            else
            {
                trainDataSet1.push_back(trainDataSet[i]);
                num_of_trainDataSet1++;
            }
        }
        lc->classify_CART(trainDataSet0, num_of_trainDataSet0, num_of_property, maxlabel);//递归划分
        rc->classify_CART(trainDataSet1, num_of_trainDataSet1, num_of_property, maxlabel);
    }
};


class decisionTree
{
    public:
    decisionTreeNode* _root;
    int num_of_property;
    int maxlabel;

    decisionTree(decisionTreeNode* root=NULL)
    {
        _root = root;
    }
    float test(vector<trainData> &testDataSet, int num_of_testData, ofstream &outputFile)//测试，打印结果到outputFile，返回准确率
    {
        int num_of_right = 0;
        for(int i = 0; i < num_of_testData; i++)
        {
            decisionTreeNode* p = _root;
            while(!p->isLeaf())
            {
                if(testDataSet[i].property[p->property] == 0)
                {p = p->lc;}
                else
                {p = p->rc;}
            }
            if(p->return_label == testDataSet[i].label)
            {
                num_of_right++;
            }
            outputFile << p->return_label+1 << endl;
        }
        float accuracy = (float)num_of_right / num_of_testData;
        return accuracy;
    }
};

float Ent(vector<trainData> &trainDataSet, int num_of_trainData,int maxlabel)//计算信息熵
{
    int num_of_label[maxlabel];
    for(int i = 0; i < maxlabel; i++)
    {
        num_of_label[i] = 0;
    }
    for(int i = 0; i < num_of_trainData; i++)//统计每个类别的数量
    {
        num_of_label[trainDataSet[i].label]++;
    }
    float p[maxlabel];//每个类别的概率
    for(int i = 0; i < maxlabel; i++)
    {
        p[i] = (float)num_of_label[i] / num_of_trainData;
    }
    float Ent=0;
    for(int i = 0; i < maxlabel; i++)
    {
        if(p[i] != 0)
        Ent -= p[i] * log2(p[i]);
    }
    return Ent;
}

float Gini(vector<trainData> &trainDataSet, int num_of_trainData,int maxlabel)//计算基尼指数
{
    int num_of_label[maxlabel];
    for(int i = 0; i < maxlabel; i++)
    {
        num_of_label[i] = 0;
    }
    for(int i = 0; i < num_of_trainData; i++)
    {
        num_of_label[trainDataSet[i].label]++;
    }
    float p[maxlabel];//类别概率
    for(int i = 0; i < maxlabel; i++)
    {
        p[i] = (float)num_of_label[i] / num_of_trainData;
    }
    float Gini=1;
    for(int i = 0; i < maxlabel; i++)
    {
        Gini -= p[i] * p[i];
    }
    return Gini;
}

float Ent_A(vector<trainData> &trainDataSet,int num_of_trainData,int maxlabel,int A)//计算被A分类后的信息熵
{
    int num_of_label_A0[maxlabel];//A属性为0的某类别数量
    int num_of_label_A1[maxlabel];//A属性为1的某类别数量
    int num_of_A0 = 0;//A属性为0的数量
    int num_of_A1 = 0;//A属性为1的数量
    for(int i = 0; i < maxlabel; i++)
    {
        num_of_label_A0[i] = 0;
        num_of_label_A1[i] = 0;
    }
    for(int i = 0; i < num_of_trainData; i++)
    {
        if(trainDataSet[i].property[A] == 0)
        {
            num_of_label_A0[trainDataSet[i].label]++;
            num_of_A0++;
        }
        else
        {
            num_of_label_A1[trainDataSet[i].label]++;
            num_of_A1++;
        }
    }
    if(num_of_A0 == 0 || num_of_A1 == 0)//如果A属性为0或1的数量为0，说明该属性对于该数据集没有意义，返回最大熵
    {
        return log2(maxlabel);
    }
    float p_A0[maxlabel];//A属性为0的某类别概率
    float p_A1[maxlabel];//A属性为1的某类别概率
    for(int i = 0; i < maxlabel; i++)
    {
        p_A0[i] = (float)num_of_label_A0[i] / num_of_A0;
        p_A1[i] = (float)num_of_label_A1[i] / num_of_A1;
    }
    float Ent_A0=0;
    float Ent_A1=0;
    for(int i = 0; i < maxlabel; i++)
    {
        if(p_A0[i] != 0)
        Ent_A0 -= p_A0[i] * log2(p_A0[i]);
        if(p_A1[i] != 0)
        Ent_A1 -= p_A1[i] * log2(p_A1[i]);
    }
    float Ent_A = (float)num_of_A0 / num_of_trainData * Ent_A0 + (float)num_of_A1 / num_of_trainData * Ent_A1;
    return Ent_A;
}

float Gini_A(vector<trainData> &trainDataSet,int num_of_trainData,int maxlabel,int A)//计算被A属性划分后的基尼指数
{
    int num_of_label_A0[maxlabel];//A属性为0的某类别数量
    int num_of_label_A1[maxlabel];//A属性为1的某类别数量
    int num_of_A0 = 0;//A属性为0的数量
    int num_of_A1 = 0;//A属性为1的数量
    for(int i = 0; i < maxlabel; i++)
    {
        num_of_label_A0[i] = 0;
        num_of_label_A1[i] = 0;
    }
    for(int i = 0; i < num_of_trainData; i++)
    {
        if(trainDataSet[i].property[A] == 0)
        {
            num_of_label_A0[trainDataSet[i].label]++;
            num_of_A0++;
        }
        else
        {
            num_of_label_A1[trainDataSet[i].label]++;
            num_of_A1++;
        }
    }
    if(num_of_A0 == 0 || num_of_A1 == 0)//如果A属性为0或1的数量为0，说明该属性对于该数据集没有意义，返回1
    {
        return 1;
    }
    float p_A0[maxlabel];//A属性为0的某类别概率
    float p_A1[maxlabel];//A属性为1的某类别概率
    for(int i = 0; i < maxlabel; i++)
    {
        p_A0[i] = (float)num_of_label_A0[i] / num_of_A0;
        p_A1[i] = (float)num_of_label_A1[i] / num_of_A1;
    }
    float Gini_A0=1;
    float Gini_A1=1;
    for(int i = 0; i < maxlabel; i++)
    {
        Gini_A0 -= p_A0[i] * p_A0[i];
        Gini_A1 -= p_A1[i] * p_A1[i];
    }
    float Gini_A = (float)num_of_A0 / num_of_trainData * Gini_A0 + (float)num_of_A1 / num_of_trainData * Gini_A1;
    return Gini_A;
}

decisionTree* build_ID3(vector<trainData> &trainDataSet, int num_of_trainData, int num_of_property, int maxlabel)
{
    decisionTreeNode* root = new decisionTreeNode;
    decisionTree* treeID3=new decisionTree(root);
    root->classify_ID3(trainDataSet,num_of_trainData, num_of_property, maxlabel);
    return treeID3;
}

decisionTree* build_CART(vector<trainData> &trainDataSet, int num_of_trainData, int num_of_property, int maxlabel)
{
    decisionTreeNode* root = new decisionTreeNode;
    decisionTree* treeCART=new decisionTree(root);
    root->classify_CART(trainDataSet,num_of_trainData, num_of_property, maxlabel);
    return treeCART;
}

void readData( ifstream &inputFile, vector<trainData> &trainDataSet, int num_of_trainData, int num_of_property)//读取数据集到trainDataSet
{
    for(int i = 0; i < num_of_trainData; i++)
    {
        for(int j = 0; j < num_of_property; j++)
        {
            inputFile >> trainDataSet[i].property[j];
        }
        inputFile >> trainDataSet[i].label;
        trainDataSet[i].label--;
    }
}



int main()
{
    /*建立决策树*/
    ifstream inputFile("data_train.in");
    int maxlabel=3;//类别数量
    int num_of_trainData, num_of_property;
    inputFile >> num_of_trainData >> num_of_property;//读取训练数据的数量和属性的数量
    vector<trainData> trainDataSet(num_of_trainData, trainData(num_of_property));
    readData(inputFile, trainDataSet, num_of_trainData, num_of_property);//读取data_train.in到trainDataSet
    inputFile.close();

    decisionTree* ID3 = build_ID3(trainDataSet, num_of_trainData, num_of_property, maxlabel);//建立决策树
    decisionTree* CART = build_CART(trainDataSet, num_of_trainData, num_of_property, maxlabel);

    ifstream inputFile2("data_test.in");//读取测试数据集
    int num_of_testData;//测试集大小
    inputFile2 >> num_of_testData >> num_of_property;
    vector<trainData> testDataSet(num_of_testData, trainData(num_of_property));
    readData(inputFile2, testDataSet, num_of_testData, num_of_property);
    inputFile2.close();

    /*进行测试*/
    ofstream outputFile1;
    outputFile1.open("result_ID3.out");//输出ID3决策树的结果
    float accuID3=ID3->test(testDataSet, num_of_testData, outputFile1);//测试决策树
    printf("ID3 accuracy:%f\n",accuID3);
    ofstream outputFile2;
    outputFile2.open("result_CART.out");//输出CART决策树的结果
    float accuCART=CART->test(testDataSet, num_of_testData, outputFile2);//测试决策树
    printf("CART accuracy:%f\n",accuCART);
    outputFile1.close();
    outputFile2.close();
    return 0;
}