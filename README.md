# Earthquake_usgs
api for earthquake.usgs.gov site for getting earthquake information
# main
```cpp
#include "Earthquake_usgs.h"
#include <iostream>

int main() {
   Earthquake_usgs api;
// Запрос: https://earthquake.usgs.gov/fdsnws/event/1/query?format=geojson&starttime=2023-03-01&endtime=2023-03-02&minmagnitude=5
    auto query = api.query(
    0,              // limit
    0,              // offset  
    "2023-03-01",  // starttime
    "2023-03-02",  // endtime
    "",             // updatedafter
    0, 0, 0, 0,    // географические параметры
    0, 0, 0, 0,    // границы прямоугольной области
    5.0f           // minmagnitude - это ключевой параметр
    ).then([](json::value result) {
        std::cout << result<< std::endl;
    });
    query.wait();
    
    return 0;
}
```

# Launch (your script)
```
g++ -std=c++11 -o main main.cpp -lcpprest -lssl -lcrypto -lpthread -lboost_system -lboost_chrono -lboost_thread
./main
```


