#ifndef EARTHQUAKE_USGS_H
#define EARTHQUAKE_USGS_H

#include <cpprest/http_client.h>
#include <cpprest/json.h>
#include <pplx/pplx.h>
#include <iostream>
#include <string>
#include <vector>

using namespace web;
using namespace web::http;
using namespace web::http::client;

class Earthquake_usgs {
private:
    std::string api_base = "https://earthquake.usgs.gov/fdsnws/event/1";
    http_client_config client_config;
    
    http_request create_request(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_request request;
        
        if (method == "GET") {
            request.set_method(methods::GET);
        } else if (method == "POST") {
            request.set_method(methods::POST);
        } else if (method == "PUT") {
            request.set_method(methods::PUT);
        } else if (method == "DEL") {
            request.set_method(methods::DEL);
        }
        
        request.set_request_uri(utility::conversions::to_string_t(endpoint));
        
        // Set headers
        request.headers().add(U("Host"), U("earthquake.usgs.gov"));
        request.headers().add(U("Content-Type"), U("application/json"));
        request.headers().add(U("User-Agent"), U("Mozilla/5.0 (X11; Linux x86_64; rv:109.0) Gecko/20100101 Firefox/115.0"));
        
        if (!data.empty() && (method == "POST" || method == "PUT")) {
            request.set_body(data);
        }
        
        return request;
    }
    
    std::string build_query_params(const std::map<std::string, std::string>& params) {
        if (params.empty()) return "";
        
        std::string query = "?";
        bool first = true;
        for (const auto& param : params) {
            if (!param.second.empty()) {
                if (!first) query += "&";
                // Кодируем значения параметров
                auto encoded_value = web::uri::encode_data_string(utility::conversions::to_string_t(param.second));
                query += param.first + "=" + utility::conversions::to_utf8string(encoded_value);
                first = false;
            }
        }
        return query;
    }
    
    pplx::task<json::value> make_api_call(const std::string& endpoint, const std::string& method, const std::string& data = "") {
        http_client client(utility::conversions::to_string_t(api_base), client_config);
        auto request = create_request(endpoint, method, data);

        return client.request(request)
            .then([](http_response response) {
                if (response.status_code() == status_codes::OK) {
                    return response.extract_json();
                } else {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("HTTP Error: ") + utility::conversions::to_string_t(std::to_string(response.status_code())));
                    error_obj[U("success")] = json::value::boolean(false);
                    return pplx::task_from_result(error_obj);
                }
            })
            .then([](pplx::task<json::value> previousTask) {
                try {
                    return previousTask.get();
                } catch (const std::exception& e) {
                    json::value error_obj;
                    error_obj[U("error")] = json::value::string(
                        U("Exception: ") + utility::conversions::to_string_t(e.what()));
                    error_obj[U("success")] = json::value::boolean(false);
                    return error_obj;
                }
            });
    }

public:
    Earthquake_usgs(){
        client_config.set_validate_certificates(false);
    }

    pplx::task<json::value> query(int limit = 0,int offset = 0,const std::string& starttime = "", const std::string& endtime = "", const std::string& updatedafter = "", float latitude = 0, float longitude = 0, float maxradiuskm = 0, float minradiuskm = 0, float minlatitude = 0, float maxlatitude = 0, float minlongitude = 0, float maxlongitude = 0, float minmagnitude = 0, float maxmagnitude = 0, const std::string& magnitudetype = "", const std::string& eventtype = "", const std::string& orderby = "",bool includeallmagnitudes = false,bool includeallorigins = false,bool includearrivals = false, const std::string& includedeleted = "") {
    
        std::map<std::string, std::string> params;

        params["format"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t("geojson")));

        if (!starttime.empty())params["starttime"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(starttime)));
    
        if (!endtime.empty())params["endtime"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(endtime)));
    
        if (!updatedafter.empty())params["updatedafter"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(updatedafter)));

        if (latitude != 0)params["latitude"] = std::to_string(latitude);
    
        if (longitude != 0)params["longitude"] = std::to_string(longitude);
    
        if (maxradiuskm != 0)params["maxradiuskm"] = std::to_string(maxradiuskm);
    
        if (minradiuskm != 0)params["minradiuskm"] = std::to_string(minradiuskm);
    
        if (minlatitude != 0)params["minlatitude"] = std::to_string(minlatitude);
    
        if (maxlatitude != 0)params["maxlatitude"] = std::to_string(maxlatitude);
    
        if (minlongitude != 0)params["minlongitude"] = std::to_string(minlongitude);
    
        if (maxlongitude != 0)params["maxlongitude"] = std::to_string(maxlongitude);

        if (minmagnitude != 0)params["minmagnitude"] = std::to_string(minmagnitude);
    
        if (maxmagnitude != 0)params["maxmagnitude"] = std::to_string(maxmagnitude);
    
        if (!magnitudetype.empty())params["magnitudetype"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(magnitudetype)));
    
        if (!eventtype.empty())params["eventtype"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(eventtype)));
    
        if (limit > 0)params["limit"] = std::to_string(limit);
    
        if (offset > 0)params["offset"] = std::to_string(offset);
    
        if (!orderby.empty())params["orderby"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(orderby)));
    
        if (includeallmagnitudes)params["includeallmagnitudes"] = "true";
    
        if (includeallorigins)params["includeallorigins"] = "true";
    
        if (includearrivals)params["includearrivals"] = "true";
    
        if (!includedeleted.empty())params["includedeleted"] = utility::conversions::to_utf8string(web::uri::encode_data_string(utility::conversions::to_string_t(includedeleted)));
    
        return make_api_call("/query" + build_query_params(params), "GET");
    }

    pplx::task<json::value> get_count(){
        return make_api_call("/count?format=geojson","GET");
    }

};
#endif
