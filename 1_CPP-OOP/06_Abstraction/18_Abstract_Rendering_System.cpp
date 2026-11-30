#include <iostream>
#include <string>

using namespace std;

// ১. Abstract Graphics Interface
class IRenderer {
public:
    virtual void clearScreen() = 0;
    virtual void drawPolygon(int vertices) = 0;
    virtual void swapBuffers() = 0;
    virtual ~IRenderer() {}
};

// ২. Concrete Implementation for OpenGL (Cross-Platform)
class OpenGLRenderer : public IRenderer {
public:
    void clearScreen() override {
        cout << "[OpenGL] Executing: glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);" << endl;
    }

    void drawPolygon(int vertices) override {
        cout << "[OpenGL] Executing: glDrawArrays(GL_POLYGON, 0, " << vertices << ");" << endl;
    }

    void swapBuffers() override {
        cout << "[OpenGL] Swapping front and back buffers (glfwSwapBuffers)." << endl;
    }
};

// ৩. Concrete Implementation for DirectX (Windows Only)
class DirectXRenderer : public IRenderer {
public:
    void clearScreen() override {
        cout << "[DirectX] Executing: d3dContext->ClearRenderTargetView(renderTarget, color);" << endl;
    }

    void drawPolygon(int vertices) override {
        cout << "[DirectX] Executing: d3dContext->Draw(" << vertices << ", 0);" << endl;
    }

    void swapBuffers() override {
        cout << "[DirectX] Presenting Swap Chain (swapChain->Present(1, 0))." << endl;
    }
};

// ক্লায়েন্ট ফাংশন (3D Application)
void render3DScene(IRenderer* renderer) {
    cout << "\n--- Rendering Next Frame ---" << endl;
    
    renderer->clearScreen();
    cout << "  -> Drawing a 3D Cube (8 Vertices)..." << endl;
    renderer->drawPolygon(8);
    renderer->swapBuffers();
    
    cout << "--- Frame Rendered ---" << endl;
}

int main() {
    cout << "--- Abstract Graphics Rendering Pipeline ---" << endl;

    // যদি ইউজার উইন্ডোজে গেম রান করে
    cout << "\n[OS Detected: Windows 11]" << endl;
    IRenderer* dxRenderer = new DirectXRenderer();
    render3DScene(dxRenderer);

    // যদি ইউজার লিনাক্সে গেম রান করে
    cout << "\n[OS Detected: Ubuntu Linux]" << endl;
    IRenderer* glRenderer = new OpenGLRenderer();
    render3DScene(glRenderer);

    delete dxRenderer;
    delete glRenderer;

    return 0;
}























/**
 * Topic: Abstract Rendering System (Graphics API Abstraction)
 * File: 18_Abstract_Rendering_System.cpp
 * 
 * [Bengali Explanation / বাংলা ব্যাখ্যা]
 * যখন আমরা স্ক্রিনে কোনো থ্রিডি অবজেক্ট (3D Object) রেন্ডার করি, তখন উইন্ডোজের জন্য DirectX 
 * এবং লিনাক্স/ম্যাকের জন্য OpenGL বা Vulkan ব্যবহার করতে হয়। প্রতিটি API এর কোডিং সিনট্যাক্স 
 * সম্পূর্ণ আলাদা। তাই এই গ্রাফিক্স ইঞ্জিনগুলোকে একটি অ্যাবস্ট্রাক্ট লেয়ারের নিচে হাইড করে রাখা হয়।
 * 
 * আর্কিটেকচার:
 * ১. Base Class `IRenderer`: থ্রিডি অবজেক্ট (যেমন পলিগন বা কিউব) আঁকার অ্যাবস্ট্রাক্ট ইন্টারফেস।
 * ২. Derived Classes (`OpenGLRenderer`, `DirectXRenderer`): এরা প্ল্যাটফর্ম-স্পেসিফিক 
 *    গ্রাফিক্স ড্রাইভারের সাথে কথা বলে।
 */