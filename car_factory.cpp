using namespace std;
#include <iostream>
#include <string>
#include <stdexcept>


class Engine
{
public:
virtual ~Engine()=default;
virtual void increase()=0;
virtual void decrease()=0;
virtual void speedChange(int speed)=0;
virtual string name() const =0;

};

class GasEngine :public Engine{
    int current_speed=0;
public:
    void increase() override{
        ++ current_speed;
        cout<<"gas engine  internal speed : "<<current_speed<<" km/h"<<endl;
    }
    void decrease() override{
        if(current_speed>0){
            
            --current_speed;
            cout<<"gas engine  internal speed: "<<current_speed<<" km/h"<<endl;
        }
    }

    void speedChange(int speed)override{
        cout<<"car with gas engine speed : "<<speed<<" km/h"<<endl;

    }

    string  name()const override {
        return "gas engine";
    }
};

class ElectricEngine :public Engine{
    int cuurent_speed=0;

public:
    void increase()override{
        ++cuurent_speed;
        cout<<"electric engine internal speed :"<<cuurent_speed<<" km/h"<<endl;
    }
   void decrease() override {
    if (cuurent_speed > 0) --cuurent_speed;
    cout << "electric engine internal speed : " << cuurent_speed <<" km/h"<< endl;
}

    void speedChange(int speed)override{
        cout<<"car with electric engine speed : "<<speed<<" km/h"<<endl;
    }

    string name()const override{
        return "electric engine";
    }

};

class HybridEngine : public Engine {
    int current_speed = 0;  

    ElectricEngine Elec_Engine;
    GasEngine      Gas_Engine;
    Engine*        activeEngine = &Elec_Engine;

    Engine* ChooseEngine(int speed) {
        return (speed < 50) ? static_cast<Engine*>(&Elec_Engine) : static_cast<Engine*>(&Gas_Engine);
    }

public:
    void increase() override {
        ++current_speed;
        cout << "hybrid (" << activeEngine->name() 
             << ") internal speed: " << current_speed << " km/h" << endl;
    }
  
    void decrease() override {
        if (current_speed > 0) {
            --current_speed;
            cout << "hybrid (" << activeEngine->name() 
                 << ") internal speed: " << current_speed << " km/h" << endl;
        }
    }

    void speedChange(int speed) override {
        Engine* newEngine = ChooseEngine(speed);
        if (newEngine != activeEngine)
            cout << "hybrid switching to " << newEngine->name() << endl;
        activeEngine = newEngine;
        cout << "car hybrid engine running " << activeEngine->name()
             << " with speed " << speed << " km/h" << endl;
        activeEngine->speedChange(speed);
    }

    string name() const override { return "Hybrid engine"; }
};

class Car {
    static constexpr int max_speed=200;
    static constexpr int step=20;

    Engine* car_engine;
    int     car_speed   = 0;
    bool    car_running = false;

    void notifyEngine() {
         car_engine->speedChange(car_speed); 
        }
    void engineInternelSpeddIncresed(){
        car_engine->increase();
    }
    void engineInternelSpeddDecreased(){
        car_engine->decrease();
    }

public:
    explicit Car(Engine* engine) : car_engine(engine) {}

    void setEngine(Engine* engine) {
        if (car_running) {
            cout<<"cannot replace engine while car is running."<<endl;
            return; 
        }
        car_engine = engine;
        cout << "car Engine replaced with " << car_engine->name() << endl;
    }

    void start() {
        if (car_running) { 
            cout << "Car Already started"<<endl; return; 
        }
        car_speed = 0;
        car_running = true;
        cout << "car Started with " << car_engine->name() << " at 0 km/h"<<endl;
        notifyEngine();
    }

    void stop() {
        if (!car_running) {
             cout << "car Already stopped."<<endl; return; 
            }
        if (car_speed != 0) { 
            cout << "car Cannot stop: speed must be 0 current: " << car_speed <<endl; return; 
        }
        car_running = false;
        cout << "car Stopped."<<endl;
    }

    void accelerate() {
        if (!car_running) {
             cout << "car Cannot accelerate: car is not running."<<endl; return; 
            }
        if (car_speed >= max_speed) {
             cout << "car Already at max speed " << max_speed << " km/h)."<<endl; return; 
            }
        car_speed += step;
        cout << "car Accelerating : " << car_speed << " km/h"<<endl;
        notifyEngine();
        engineInternelSpeddIncresed();
    }

    void brake() {
        if (!car_running) {
            cout << "car Cannot brake: car is not running"<<endl; return; 
        }
        if (car_speed <= 0) {
             cout << "car Already at 0 km/h"<<endl; return; 
        }
        car_speed -= step;
        cout << "car Braking : " << car_speed << " km/h"<<endl;
        notifyEngine();
        engineInternelSpeddDecreased();
    }

    int  speed()   const { return car_speed; }
    bool running() const { return car_running; }
};

enum class EngineType {Hybrid,Electric,Gas};

class CarFactory{

public:
    static Car* CreateCar(EngineType carEngine){
        Engine* engine=makeEngine(carEngine);
        cout<<"creating car egine with "<<engine->name()<<endl;
        return new Car(engine);
    }

    static void replacingEngine(EngineType carEngine,Car& car){
        Engine* engine=makeEngine(carEngine);
        cout<<"replacing Engine : "<<engine->name()<<endl;
        car.setEngine(engine);
    }

private:
    static Engine* makeEngine(EngineType engineType) {
        switch (engineType) {
            case EngineType::Gas:
                return new GasEngine();

            case EngineType::Electric:
                return new ElectricEngine();

            case EngineType::Hybrid:
                return new HybridEngine();

            default:
                cout << "Invalid engine type" << endl;
                return nullptr;
        }
    }
};


int main() {
    // car with gas engine 
   Car* gasCar = CarFactory::CreateCar(EngineType::Gas);
    gasCar->start();
    gasCar->accelerate();   
    gasCar->accelerate();   
    gasCar->brake();        
    gasCar->brake();        
    gasCar->stop();
    
    cout<<endl;

    // test electric car
    Car* electricCar = CarFactory::CreateCar(EngineType::Electric);
    electricCar->start();
    electricCar->accelerate();  
    electricCar->accelerate();  
    electricCar->brake();       
    electricCar->brake();       
    electricCar->stop();

        cout<<endl;

    //test hybrid car
    Car* hybridCar = CarFactory::CreateCar(EngineType::Hybrid);
    hybridCar->start();
    hybridCar->accelerate();   
    hybridCar->accelerate();   
    hybridCar->accelerate();   
    hybridCar->accelerate();  
    hybridCar->brake();        
    hybridCar->brake();        
    hybridCar->brake();        
    hybridCar->brake();        
    hybridCar->stop();

    cout<<endl;

    // switch engine 
    CarFactory::replacingEngine( EngineType::Hybrid,*electricCar);
    electricCar->start();
    electricCar->accelerate();   
    electricCar->accelerate();   
    electricCar->accelerate();   
    electricCar->brake();        
    electricCar->brake();        
    electricCar->brake();
    electricCar->accelerate();       
    electricCar->accelerate();       
    electricCar->accelerate();       
    electricCar->stop();

    cout<<endl;
    
  // test stop while  moving
    gasCar->start();
    gasCar->accelerate();   
    gasCar->stop();         
    gasCar->brake();       
    gasCar->stop();         

    cout <<endl;

    //  Max speed  
    Car* testCar = CarFactory::CreateCar(EngineType::Gas);
    testCar->start();
    for (int i = 0; i < 12; ++i) testCar->accelerate();  // 10×20=200
    for (int i = 0; i < 11; ++i) testCar->brake();       // back to 0
    testCar->stop();

    // clean up
    delete gasCar;
    delete electricCar;
    delete hybridCar;
    delete testCar;

    return 0;
};
