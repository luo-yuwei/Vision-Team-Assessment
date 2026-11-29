# 1. 定义父类：Vehicle（车辆）
class Vehicle:
    def __init__(self, name, wheels):
        self._name = name  
        self._wheels = wheels
    
    def get_info(self):
        return f"这是一辆 {self._name}，有 {self._wheels} 个轮子。"

    def horn(self):
        print("发出原始的喇叭声")

# 2. 定义子类：Car（汽车），继承自 Vehicle
class Car(Vehicle):
    def __init__(self, name):
        super().__init__(name, wheels=4) 

    def horn(self):
        print(f"{self._name} 鸣笛：滴滴滴！")

# 3. 定义子类：E-Bike（电动车），继承自 Vehicle
class EBike(Vehicle):
    def __init__(self, name):
        super().__init__(name, wheels=2) 

    def horn(self):
        print(f"{self._name} 鸣笛：铃铃铃！")

if __name__ == "__main__":
    my_car = Car("白比亚迪")
    my_ebike = EBike("九号")

    print(my_car.get_info())    
    print(my_ebike.get_info())  

    my_car.horn()   
    my_ebike.horn() 
