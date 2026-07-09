//
// Created by Takashi Michikawa on 2019-02-13.
//

#ifndef MI_VIEWER_WINDOW_HPP
#define MI_VIEWER_WINDOW_HPP 1
#define GL_SILENCE_DEPRECATION 1 // for Mac
#include <GLFW/glfw3.h>
#include <tuple>
class ViewerWindow {
private:
        ::GLFWwindow* window_;
        std::tuple<double, double> old_;
public:
        ViewerWindow ( const int width, const int height, const std::string& windowName ) : window_(::glfwCreateWindow( width, height, windowName.c_str(), nullptr, nullptr )), old_({0,0}) {
                ::glfwMakeContextCurrent( this->window_ );
                ::glfwSetFramebufferSizeCallback( this->window_, ViewerWindow::resize );
        }
        
        ~ViewerWindow(){
                ::glfwTerminate();
        }
        
        bool operator ! (){
                return ! this->getWindow();
        }
        
        ::GLFWwindow* getWindow() {
                return this->window_;
        }
        
        void
        getMousePosition( std::tuple<double, double> & oldp, std::tuple<double, double> & newp){
                oldp = this->old_;
                double mx, my;
                int w, h;
                ::glfwGetCursorPos( this->getWindow(), &mx, &my );
                ::glfwGetWindowSize( this->getWindow(), &w, &h );
                const int r = std::min(w, h);
                newp = {( 2.0 * mx - w ) / r, ( h - 2.0 * my ) / r};
                this->old_ = newp;
        }
        void
        getMousePosition( double& ox, double& oy, double& nx, double& ny ){
                std::tie(ox, oy) = this->old_;
                double mx, my;
                int w, h;
                ::glfwGetCursorPos( this->getWindow(), &mx, &my );
                ::glfwGetWindowSize( this->getWindow(), &w, &h );
                const int r = std::min(w, h);
                nx = ( 2.0 * mx - w ) / r;
                ny = ( h - 2.0 * my ) / r;
                this->old_ = {nx, ny};
        }
        
        [[nodiscard]]
        double getAspectRatio() const {
                int w, h;
                ::glfwGetWindowSize( this->window_, &w, &h );
                return  w * 1.0 / h ;
        }
        
        static void resize ( ::GLFWwindow* window, int width, int height ){
                ::glfwMakeContextCurrent( window );
                ::glViewport( 0, 0, width, height );
        }
};

#endif //MI_VIEWER_WINDOW_HPP
