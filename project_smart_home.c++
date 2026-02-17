#include <iostream>
#include <string>
#include <vector>
#define N 10

class smarthome
{
public:
    // constructor (to make fast new class members)
    smarthome smart_dev(std::string name, int battery)
    {
        device_name = name;
        batterylevel = battery;
        on_off = false;
        charge_it = false;
        std::cout << "Device" << device_name << " is installed and ready" << std::endl;
    }
    /*this is a wrong way to create N members
    smarthome buffer_creator()
    {
        smarthome buffer[N+1] = {};
        std::string name;
        int battery;
        for (int i = 0; i <= N; i++)
        {
            buffer[i] = smart_dev(name, battery);
        }
        return *buffer;

    }
        because the buffer will only stay in local memory of buffer_creator and wont pass to main()
        and also smarthome type only returns one member*/
    // so ill use a vector (dynammic array):

    std::vector<smarthome> create_devices(int num)
    {
        std::vector<smarthome> my_list; // to buffer
        std::string name;
        int battery;
        for (int i = 0; i < num; i++)
        {
            // creating object
            std::cout << "Enter name for device " << i + 1 << ": ";
            std::cin >> name;

            std::cout << "Enter battery level: ";
            std::cin >> battery;

            // using constructor
            //.push_back is a method to get an object and push it to the end of list
            // we create th object and push it to the end of the list
            my_list.push_back(smart_dev(name, battery));
        }
    }

    // DATA (member variables)-->Whats in the house

    std::string device_name;

    int batterylevel = 100;
    bool health = 1;
    bool charge_it;
    bool on_off;

    // ACTIONS (member functions) --> What does each device do?
    void greet()
    {
        std::cout << "Hello! I am " << device_name << " and my battery is " << batterylevel << "%. " << std::endl;
    }

    void self_scan()
    {
        if (health == 1)
        {
            std::cout << ("My health is fine.") << std::endl;
        }
        else
        {
            std::cout << ("My health is shit. I need maintenance") << std::endl;
        }
        if (batterylevel > 5 && batterylevel <= 25)
        {
            std::cout << ("I need a charge!") << std::endl;
        }
        else if (batterylevel > 25)
        {
            std::cout << "Battery level is optimal." << std::endl;
        }
        else if (batterylevel <= 5 && batterylevel > 0)
        {
            std::cout << ("My battery is running out soon.") << std::endl;
        }
        else
        {
            std::cout << ("Could not connect to device. Battery is dead.") << std::endl;
        }
        // health and battery
    }
    smarthome choose_dev()
    {
    }
    void modes()
    {
        std::cout << "What should i do today?" << std::endl;

        int modequestion = 1;
        while (modequestion != 0)
        {

            std::cout << "Choose 1 to turn on." << '\n'
                      << "Choose 2 to self scan (health&battery)." << '\n'
                      << "Choose 3 to fully charge." << std::endl
                      << "Press 0 to exit and shut down the " << device_name << "." << '\n';
            std::cin >> std::ws >> modequestion;

            switch (modequestion)
            {
            case 0:
                std::cout << "Have a good day.";
                on_off = 0;

                break;
            case 1:
                std::cout << "Me (" << device_name << ") is on." << std::endl;
                on_off = 1;

                break;
            case 2:
                self_scan();
                break;
            case 3:
                charge_it = 1;
                batterylevel = 100;
                break;
            default:
                std::cout << "Could not understand the task." << std::endl;
                break;
            }
        }
    }
    void device_functions()
    {

        // switch
    }
};

int main()
{

    smarthome dishwasher, AC, broom, lights;

    // creating object 1
    dishwasher.device_name = "Dishwasher";
    dishwasher.batterylevel = 100;
    dishwasher.greet();
    dishwasher.self_scan();
    // object 2
    AC.device_name = "Air-Conditioning";
    AC.batterylevel = 100;
    // object 3
    broom.device_name = "CleanBot";
    broom.batterylevel = 22;
    // object 4
    lights.device_name = "Lightbulbs";
    lights.batterylevel = 45;
    // using smarthome constructor
    smarthome smart_dev(std::string camera, int battery = 72);

    // choosing device
    int choice;
    smarthome *chosen = nullptr;
    std::cout
        << "Choose 1 for Dishwasher" << '\n'
        << "Choose 2 for Air-Conditioning" << '\n'
        << "Choose 3 for CleanBot" << '\n'
        << "Choose 4 for Lightbulbs" << '\n'

        ;
    std::cin >> std::ws >> choice;

    switch (choice)
    {
    case 1:
        chosen = &dishwasher;
        break;

    case 2:
        chosen = &AC;
        break;

    case 3:
        chosen = &broom;
        break;
    case 4:
        chosen = &lights;
        break;
    default:
        std::cout << "There is no appliance like this" << '\n';
    };
    // chosen device's outputs
    chosen->greet();
    // ή διαφορετικά
    (*chosen).modes();

    return 0;
}
