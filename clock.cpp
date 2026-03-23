
#include<glad/glad.h>
#include<GLFW/glfw3.h>
#include<vector>
#include<math.h>
#include<iostream>
#include<time.h>
//#include <windows.h>
// #define GLFW_EXPOSE_NATIVE_WIN32
// #include <GLFW/glfw3.h>
// #include <GLFW/glfw3native.h>
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define Width 800
#define radius 0.8f
#define segment 200
#define Height 600
#define ticklensmall 0.05f
#define hourhandradius 0.4f
#define secondhandradius 0.6f
#define minutehandradius 0.5f
#define ticklenlarge 0.1f
#define radianconverter 3.14159/180

const char* vertexshadersource = R"(
#version 330 core
layout (location =0) in vec2 pos;
layout (location =1) in vec2 texcoord;
uniform float aspect;
out vec2 Texcoord;
void main(){
    Texcoord = texcoord;
    vec2 correc=pos;
    correc.x*=aspect;
    gl_Position = vec4(correc,0.0,1.0);
}
)";
const char* fragmentdhadersource = R"(
#version 330 core
uniform bool useTexture;
uniform sampler2D texture1;
in vec2 Texcoord;
out vec4 color;
void main(){
    if(useTexture)
        color = texture(texture1, Texcoord);
    else
        color = vec4(0.0);
}

)";


void circlevertexgenerator(std::vector<float>& circle){
    float angle =0.0f;
    for(int i=0;i<segment;i++){
        angle=((i*2*3.14159f)/segment);
        circle.push_back(cos(angle) * radius);
        circle.push_back(sin(angle) * radius);
    }
}
void ticksVertexGenerator(std:: vector<float>& ticks){
    float angle =0;
    for(int i=0;i<60;i++){
        angle = i*6*radianconverter;
        if(i%5==0){
            ticks.push_back((radius-ticklenlarge/2)*cos(angle));
            ticks.push_back((radius-ticklenlarge/2)*sin(angle));
            ticks.push_back((radius+ticklenlarge)*cos(angle));
            ticks.push_back((radius+ticklenlarge)*sin(angle));
        }
        else{
            ticks.push_back((radius-ticklensmall/2)*cos(angle));
            ticks.push_back((radius-ticklensmall/2)*sin(angle));
            ticks.push_back((radius+ticklensmall)*cos(angle));
            ticks.push_back((radius+ticklensmall)*sin(angle));
        }
    }
}
void drawhands(unsigned int& VAO,unsigned int& VBO){
    // time_t now;
    // time(&now);
    // tm* t_c = localtime(&now);
    // time_t t=t_c->tm_sec;
    // // t=t%(12*60*60);
    // float vertices[]={
    //     0.0f,0.0f,
    //     secondhandradius*sin((((t)*6)%360)*radianconverter),secondhandradius*cos(((t*6)%360)*radianconverter),
    //     0.0f,0.0f,
    //     minutehandradius*sin(((t/10)%360)*radianconverter),minutehandradius*cos(((t/10)%360)*radianconverter),
    //     0.0f,0.0f,
    //     hourhandradius*sin(((t/120)%360)*radianconverter),hourhandradius*cos(((t/120)%360)*radianconverter),
    // };
    time_t now = time(NULL);
    tm* t = localtime(&now);

    int sec  = t->tm_sec;
    int min  = t->tm_min;
    int hour = t->tm_hour % 12;

    float secAngle  = -(sec * 6.0f - 90.0f) * radianconverter;
    float minAngle  = -((min * 6.0f) + (sec * 0.1f) - 90.0f) * radianconverter;
    float hourAngle = -((hour * 30.0f) + (min * 0.5f)+ (sec/120.0f) - 90.0f) * radianconverter;

    float vertices[] = {
        // Second hand
        0.0f, 0.0f,
        secondhandradius * cos(secAngle), 
        secondhandradius * sin(secAngle),

        // Minute hand
        0.0f, 0.0f,
        minutehandradius * cos(minAngle), 
        minutehandradius * sin(minAngle),

        // Hour hand
        0.0f, 0.0f,
        hourhandradius * cos(hourAngle), 
        hourhandradius * sin(hourAngle),
    };
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER,VBO);
    glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER,0);

}
// void AttachToDesktop(GLFWwindow* window) {

//     HWND hwnd = glfwGetWin32Window(window);

//     HWND progman = FindWindowW(L"Progman", NULL);
//     SendMessageTimeoutW(progman, 0x052C, 0, 0, SMTO_NORMAL, 100, nullptr);

//     HWND workerw = NULL;
//     HWND defview = NULL;

//     EnumWindows([](HWND top, LPARAM param)->BOOL {
//         HWND shell = FindWindowExW(top, NULL, L"SHELLDLL_DefView", NULL);
//         if (shell != NULL) {
//             HWND* out = (HWND*)param;
//             *out = FindWindowExW(NULL, top, L"WorkerW", NULL);
//         }
//         return TRUE;
//     }, (LPARAM)&workerw);

//     if (workerw)
//         SetParent(hwnd, workerw);

//     // Remove borders
//     LONG style = GetWindowLong(hwnd, GWL_STYLE);
//     style &= ~WS_OVERLAPPEDWINDOW;
//     SetWindowLong(hwnd, GWL_STYLE, style);

//     // Resize to screen
//     SetWindowPos(hwnd, NULL, 0, 0,
//         GetSystemMetrics(SM_CXSCREEN),
//         GetSystemMetrics(SM_CYSCREEN),
//         SWP_NOZORDER | SWP_FRAMECHANGED);
// }




void setframesize(GLFWwindow* window,int w,int h){
    glViewport(0,0,w,h);
}
int main(){
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR,3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR,3);
    glfwWindowHint(GLFW_OPENGL_PROFILE,GLFW_OPENGL_CORE_PROFILE);
    // glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);  // No title bar
    // glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);    // Always on top
    
    GLFWwindow* window = glfwCreateWindow(Width,Height,"Clock",nullptr,nullptr);
    if(!window){
        std:: cout<< "WIndow Creation Failed"<< std:: endl;
        glfwTerminate();
        return -1;
    }
    // AttachToDesktop(window);
    // HWND hwnd = glfwGetWin32Window(window);
    // LONG style = GetWindowLong(hwnd, GWL_EXSTYLE);
    // // SetWindowLong(hwnd, GWL_EXSTYLE, style | WS_EX_LAYERED | WS_EX_TRANSPARENT);
    // // SetWindowLong(hwnd, GWL_EXSTYLE | WS_EX_NOACTIVATE);
    // LONG_PTR ex = GetWindowLongPtr(hwnd, GWL_EXSTYLE);
    // SetWindowLongPtr(hwnd, GWL_EXSTYLE, ex | WS_EX_NOACTIVATE);

    // const GLFWvidmode* mode = glfwGetVideoMode(glfwGetPrimaryMonitor());
    // //glfwSetWindowSize(window, mode->width, mode->height);
    //glfwSetWindowPos(window, 1670, 770);

   // HWND hwnd = glfwGetWin32Window(window);
    // SetWindowLong(hwnd, GWL_EXSTYLE, WS_EX_LAYERED | WS_EX_TRANSPARENT);

        
   
    //glfwSetWindowPos(window,1670,770);
    glfwMakeContextCurrent(window);
    


    if(!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)){
        std:: cout<<"Glad loader failed "<< std:: endl;
        return -1;
    }
    glViewport(0, 0, Width, Height);
    glfwSetFramebufferSizeCallback(window,setframesize);
    std::vector<float> circle_vertex;
    circlevertexgenerator(circle_vertex);
    std:: vector<float> ticks_vertex;
    ticksVertexGenerator(ticks_vertex);
    float texturexoord[]={
        -1.0f,-1.0f, 0.0f,0.0f,
        1.0f,-1.0f, 1.0f,0.0f,
        1.0f, 1.0f, 1.0f,1.0f,
        -1.0f,-1.0f, 0.0f,0.0f,
        1.0f, 1.0f, 1.0f,1.0f,
        -1.0f, 1.0f, 0.0f,1.0f
    };

    unsigned int VAO1,VBO1,VBO2,VAO2,VBO3,VAO3,VBOText;
    glGenVertexArrays(1,&VAO1);
    glGenVertexArrays(1,&VAO2);
    glGenBuffers(1,&VBO1);
    glGenBuffers(1,&VBO2);
    glGenVertexArrays(1,&VAO3);
    glGenBuffers(1,&VBO3);
    glGenBuffers(1,&VBOText);
    

    // glBindVertexArray(VAO1);
    // glBindBuffer(GL_ARRAY_BUFFER,VBO1);
    // glBufferData(GL_ARRAY_BUFFER,circle_vertex.size()*sizeof(float),circle_vertex.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER,VBO2);
    glBufferData(GL_ARRAY_BUFFER,ticks_vertex.size()*sizeof(float),ticks_vertex.data(),GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER,VBO1);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void *)0);
    glEnableVertexAttribArray(0);
    
    glBindVertexArray(VAO2);
    glBindBuffer(GL_ARRAY_BUFFER,VBO2);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);

    glEnableVertexAttribArray(0);

   
    glBindVertexArray(VAO1);
    glBindBuffer(GL_ARRAY_BUFFER,VBOText);
    glBufferData(GL_ARRAY_BUFFER,sizeof(texturexoord),texturexoord,GL_STATIC_DRAW);
    // glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void *)0);
    // glEnableVertexAttribArray(1);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,4*sizeof(float),(void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,4*sizeof(float),(void*)(2*sizeof(float)));
    glEnableVertexAttribArray(1);
    
    
    glBindBuffer(GL_ARRAY_BUFFER,0);
    glBindVertexArray(0);
    
    unsigned int vertexshader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexshader,1,&vertexshadersource,nullptr);
    glCompileShader(vertexshader);

    unsigned int fragmentshader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentshader,1,&fragmentdhadersource,nullptr);
    glCompileShader(fragmentshader);

    unsigned int shaderprogram=glCreateProgram();
    glAttachShader(shaderprogram,vertexshader);
    glAttachShader(shaderprogram,fragmentshader);
    glLinkProgram(shaderprogram);

    glDeleteShader(vertexshader);
    glDeleteShader(fragmentshader);

    unsigned int texture1;
    glGenTextures(1,&texture1);
    glBindTexture(GL_TEXTURE_2D,texture1);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int width ,height,channels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char * data = stbi_load("C:/myproject/download.jpg",&width,&height,&channels,0);
    if (data) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        std::cout << "Failed to load texture!\n";
    }

    stbi_image_free(data);
    glUseProgram(shaderprogram);
    glUniform1i(glGetUniformLocation(shaderprogram,"texture1"),0);
    
    while(!glfwWindowShouldClose(window)){

        float aspect = (float)Height / (float)Width;
        glUniform1f(glGetUniformLocation(shaderprogram,"aspect"), aspect);

        
        glClearColor(1,1,1,1);
        glClear(GL_COLOR_BUFFER_BIT);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D,texture1);
        glUniform1i(glGetUniformLocation(shaderprogram,"useTexture"),1);

        glUseProgram(shaderprogram);
        glBindVertexArray(VAO1);
        glDrawArrays(GL_TRIANGLES,0,6);

        glUniform1i(glGetUniformLocation(shaderprogram,"useTexture"),0);

        // glBindVertexArray(VAO2);
        // glDrawArrays(GL_LINES,0,2*60);

        drawhands(VAO3,VBO3);
        glDrawArrays(GL_LINES,0,6);
        glfwSwapBuffers(window);
        glfwPollEvents();
        
    }
    glfwTerminate();
    return 0;

}