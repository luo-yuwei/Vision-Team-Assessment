import torch
import torch.nn as nn
#定义 MLP（多层感知机）网络结构
class SimpleMLP(nn.Module):
    def __init__(self):
        super().__init__()
        #第一层(隐藏层）：假设输入是一张 28x28 像素的灰度图，总共 784 个像素点
        #把 784 个像素点连接到 128 个隐藏神经元上，用来提取特征
        self.fc1 = nn.Linear(in_features=28*28, out_features=128)
        
        #激活函数 ReLU：给网络加入非线性
        self.relu = nn.ReLU() 
        
        #第二层（输出层）：把 128 个特征压缩成 10 个数字，代表 0-9 这十个数字的概率
        self.fc2 = nn.Linear(in_features=128, out_features=10)

    #前向传播
    def forward(self, x):
        #1拍扁（Flatten）。MLP 处理不了二维矩阵，必须把 28x28 拍成一条长线（784个点）
        x = x.view(-1, 28*28) 
        
        #2第一层计算 + 激活
        x = self.fc1(x)
        x = self.relu(x)
        
        #3第二层计算，输出最终得分
        x = self.fc2(x)
        return x
      
#2.模拟推理演示
if __name__ == "__main__":
    # 模拟输入一张图片：维度是 (Batch_size=1, 通道=1, 高=28, 宽=28)
    # 这里的 torch.randn 相当于随便弄了一堆数字，假装是一张图片
    fake_image = torch.randn(1, 1, 28, 28) 

    # 实例化（创建）我们的 MLP 模型
    mlp_model = SimpleMLP()

    # 把这张“图片”喂给模型，进行前向传播
    output_scores = mlp_model(fake_image)

    print(f"输入图片的形状: {fake_image.shape}")
    print(f"模型输出的形状: {output_scores.shape}")
    print("输出内容（代表对 10 个类别的预测得分，分越高越可能是那个数字）：")
    print(output_scores)
