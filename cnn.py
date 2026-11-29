import torch
import torch.nn as nn
#1. 定义 CNN（卷积神经网络）网络结构
class SimpleCNN(nn.Module):
    def __init__(self):
        super().__init__()
        # 第一层：卷积层
        # 输入通道是1（灰度图），输出通道是16，放大镜大小是 3x3
        self.conv1 = nn.Conv2d(in_channels=1, out_channels=16, kernel_size=3)
        
        # 激活函数：增加非线性，让模型变聪明
        self.relu = nn.ReLU()
        
        # 池化层 (Pooling Layer)：相当于把图片“打马赛克”缩小一半
        # 保留最明显的特征，减少计算量，防止模型死记硬背（过拟合）
        self.pool = nn.MaxPool2d(kernel_size=2)
        
        # 全连接层：把前面提取到的所有特征汇总，最后输出 10 个类别的得分
        # (图片经过卷积和池化后，尺寸缩小了一半，所以输入特征数是 16 * 13 * 13)
        self.fc = nn.Linear(in_features=16 * 13 * 13, out_features=10)

    # 前向传播（数据流动的路径）
    def forward(self, x):
        # 第 1 步：卷积（放大镜扫图提取特征） + 激活
        x = self.conv1(x)
        x = self.relu(x)
        
        # 第 2 步：池化（缩小图片尺寸，提取核心特征）
        x = self.pool(x)
        
        # 第 3 步：把多维的特征图“拍扁”成一维长条，为了喂给全连接层
        x = x.view(x.size(0), -1)
        
        # 第 4 步：全连接层分类，输出最终结果
        x = self.fc(x)
        return x
if __name__ == "__main__":
    #输入一张 28x28 的灰度图片
    fake_image = torch.randn(1, 1, 28, 28) 

    #创建我们的 CNN 模型
    cnn_model = SimpleCNN()

    # 把这张图片喂给模型，进行前向传播
    output_scores = cnn_model(fake_image)

    print(f"输入图片的形状: {fake_image.shape}")
    print(f"模型输出的形状: {output_scores.shape}")
    print("输出内容（代表对 10 个类别的预测得分）：")
    print(output_scores)
