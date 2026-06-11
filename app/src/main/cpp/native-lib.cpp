#include <jni.h>
#include <string>
#include <vector>
#include <curl/curl.h>
#include <json/json.h> // JSON parsing library like `jsoncpp`

// Helper function to perform an HTTP GET request
std::string performHttpGet(const std::string &url) {
    CURL *curl = curl_easy_init();
    std::string response;

    if (curl) {
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, +[](void *data, size_t size, size_t nmemb, void *userdata) -> size_t {
            ((std::string *)userdata)->append((char *)data, size * nmemb);
            return size * nmemb;
        });
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);

        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            response = "Error: " + std::string(curl_easy_strerror(res));
        }

        curl_easy_cleanup(curl);
    }

    return response;
}

// Parse JSON response to extract movie titles
std::vector<std::string> parseMovieTitles(const std::string &jsonResponse) {
    std::vector<std::string> titles;
    Json::Value root;
    Json::CharReaderBuilder readerBuilder;
    std::string errors;

    std::istringstream stream(jsonResponse); // Create a named istringstream
    if (Json::parseFromStream(readerBuilder, stream, &root, &errors)){
        const auto &movies = root["movies"];
        for (const auto &movie : movies) {
            if (movie.isMember("title")) {
                titles.push_back(movie["title"].asString());
            }
        }
    } else {
        titles.push_back("Error parsing JSON: " + errors);
    }

    return titles;
}

// Simulated API Call with extended data
std::vector<std::string> fetchDataFromApi() {
    const std::string apiUrl = "https://reactnative.dev/movies.json";
    std::string response = performHttpGet(apiUrl);
    std::vector<std::string> titles = parseMovieTitles(response);

    // Append 100 additional titles
    for (int i = 1; i <= 100; ++i) {
        titles.push_back("Generated Movie Title " + std::to_string(i));
    }

    return titles;
}

// JNI Function: Fetch data and return as a Java ArrayList
extern "C" JNIEXPORT jobject JNICALL
Java_com_cypherbyte_cppdemoapp_Screen3_fetchData(JNIEnv *env, jobject /* this */) {
    std::vector<std::string> data = fetchDataFromApi();
    jclass arrayListClass = env->FindClass("java/util/ArrayList");
    jobject arrayList = env->NewObject(arrayListClass, env->GetMethodID(arrayListClass, "<init>", "()V"));

    jmethodID addMethod = env->GetMethodID(arrayListClass, "add", "(Ljava/lang/Object;)Z");

    for (const auto &item : data) {
        jstring jItem = env->NewStringUTF(item.c_str());
        env->CallBooleanMethod(arrayList, addMethod, jItem);
        env->DeleteLocalRef(jItem);
    }

    return arrayList;
}
