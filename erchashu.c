#include <stdio.h>
#include <stdlib.h>
// 二叉树结点结构体
typedef struct BiTNode {
	int data;
	struct BiTNode *lchild;
	struct BiTNode *rchild;
} BiTNode, *BiTree;

int N; // 全局变量，表达式长度

// 递归创建二叉树
BiTree CreateBiTree(int nodelist[], int position) {
	if ((nodelist[position] == 0) || (position > N)) {
		return NULL;
	} else {
		BiTree p = (BiTree)malloc(sizeof(BiTNode));
		p->data = nodelist[position];
		p->lchild = CreateBiTree(nodelist, 2 * position);
		p->rchild = CreateBiTree(nodelist, 2 * position + 1);
		return p;
	}
}

// 计算单个表达式的值
int Get_Value(int oper, int oper1, int oper2) {
	switch ((char)oper) {
		case '*': return oper1 * oper2;
		case '/': return oper1 / oper2;
		case '+': return oper1 + oper2;
		case '-': return oper1 - oper2;
		default: return 0;
	}
}

// 递归计算表达式的值
int Calculate(BiTree T) {
	int oper1 = 0;
	// 定义表示第一操作数的变量
	int oper2 = 0;
	// 定义表示第二操作数的变量
	
	// 若表达式只有数值，则将操作数由字符转换为数字，并作为结果返回
	if ((T->lchild == NULL) && (T->rchild == NULL))
		return T->data - '0';
	else {
		// 计算左子树表达式的值，存入第一操作数变量
		oper1 = Calculate(T->lchild);
		// 计算右子树表达式的值，存入第二操作数变量
		oper2 = Calculate(T->rchild);
		// 计算单个表达式的值
		return Get_Value(T->data, oper1, oper2);
	}
}

int main() {
	BiTree T = NULL;            // 初始化空树
	int cal_result;             // 声明存放表达式值的变量
	int nodelist[8] = {' ', '*', '+', '-', '1', '2', '6', '3'};
	// 根据二叉树的顺序存储结构定义表达式对应的数组
	N = 7;                      // 将表达式的长度赋值为7
	T = CreateBiTree(nodelist, 1); // 创建以二叉链表形式存储的二叉树
	cal_result = Calculate(T);     // 计算表达式的值
	printf("Calculate result is [ %d ]\n", cal_result);
	return 0;
} 
