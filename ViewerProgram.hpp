//
// Created by Takashi Michikawa on 2019-02-13.
//
#ifndef MI_VIEWER_PROGRAM_HPP
#define MI_VIEWER_PROGRAM_HPP 1
#ifndef GL_SILENCE_DEPRECATION
#define GL_SILENCE_DEPRECATION 1
#endif//GL_SILENCE_DEPRECATION
#include <vector>
#include <format>
#include <GLFW/glfw3.h>
#include <Eigen/Dense>
#include <mi/ProgramTemplate.hpp>
#include <mi/Argument.hpp>
#include <mi/Camera.hpp>
#include <mi/OpenGlUtility.hpp>
#include <mi/PlyParser.hpp>
#include "ViewerWindow.hpp"
#include "save_depth_points.hpp"

class ViewerProgram : public mi::ProgramTemplate {
private:
        std::string input_file_;
public:
        explicit ViewerProgram (mi::Argument& arg) : mi::ProgramTemplate(arg, "viewer"), input_file_(arg.get<std::string>(arg.size() - 1)) {
                if (::glfwInit() == GL_FALSE) {
                        throw std::runtime_error("GLFW initialization failed.");
                }
        }
        ~ViewerProgram () override {
                ::glfwTerminate();
        }

        bool run () override {
                static int count = 0;
                Eigen::MatrixXd vertices, normals;
                Eigen::MatrixXi indices;
                std::ifstream fin(this->input_file_);
                fin.exceptions(std::ifstream::failbit | std::ifstream::badbit);
                mi::PlyParser parser;
                parser.parse(this->input_file_).vertex(vertices).face_indices(indices);
                normals.resize(indices.rows(), 3);
                std::transform ( indices.rowwise().begin(), indices.rowwise().end(), normals.rowwise().begin(), [&vertices](const auto idx) {
                        std::vector<Eigen::Vector3d> p = {vertices.row(idx(0)), vertices.row(idx(1)), vertices.row(idx(2))};
                        return (p[1] - p[0]).cross((p[2] - p[0])).normalized();
                });

                mi::Camera camera;
                camera.init(vertices.colwise().minCoeff(), vertices.colwise().maxCoeff());
                ViewerWindow win(640, 480, "Press D to capture the scene.");
                ::glEnable(GL_DEPTH_TEST);
                ::glClearColor(0, 0, 1, 1);
                ::glPointSize(2.0);
                std::array<::GLfloat, 4> light0_ambient{0.1f, 0.1f, 0.1f, 1.0f};
                std::array<::GLfloat, 4> light0_diffuse{1.0f, 1.0f, 1.0f, 0.0f};
                std::array<::GLfloat, 4> light0_position{0.0f, 0.0f, 1000.0f, 0.0f};
                std::array<::GLfloat, 4> light0_specular{0.4f, 0.4f, 0.4f, 1.0f};
                ::glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient.data());
                ::glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse.data());
                ::glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular.data());
                ::glLightfv(GL_LIGHT0, GL_POSITION, light0_position.data());
                ::glLightModelf(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
                ::glEnable(GL_LIGHT0);
                ::glEnable(GL_LIGHTING);
                std::cerr<<"Press D to capture depth and to convert it to ply points"<<std::endl;
                while (!::glfwWindowShouldClose(win.getWindow())) {
                        double fov = 40;
                        double zNear, zFar;
                        camera.getZNearFar(zNear, zFar);
                        ::glMatrixMode(GL_PROJECTION);
                        ::glLoadIdentity();
                        mi::OpenGlUtility::perspective(fov, win.getAspectRatio(), zNear, zFar);
                        ::glMatrixMode(GL_MODELVIEW);
                        ::glLoadIdentity();
                        Eigen::Vector3d eye, center, up;
                        camera.getLookAt(eye, center, up);
                        mi::OpenGlUtility::lookAt(eye, center, up);
                        ::glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
                        ::glBegin(GL_TRIANGLES);
                        for (int i = 0; i < indices.rows(); ++i) {
                                ::glNormal3d(normals(i, 0), normals(i, 1), normals(i, 2));
                                for (int j = 0; j < 3; ++j) {
                                        Eigen::Vector3d p = vertices.row(indices.row(i)(j));
                                        ::glVertex3d(p.x(), p.y(), p.z());
                                }
                        }
                        ::glEnd();
                        ::glfwSwapBuffers(win.getWindow());
                        ::glfwWaitEvents();
                        std::tuple<double, double> oldp, newp;
                        win.getMousePosition(oldp, newp);
                        if (::glfwGetMouseButton(win.getWindow(), GLFW_MOUSE_BUTTON_1) != GLFW_RELEASE) {
                                camera.rotate(std::get<0>(oldp), std::get<1>(oldp),std::get<0>(newp), std::get<1>(newp));
                        } else if (::glfwGetKey(win.getWindow(), GLFW_KEY_UP) != GLFW_RELEASE) {
                                camera.zoom(true);
                        } else if (::glfwGetKey(win.getWindow(), GLFW_KEY_DOWN) != GLFW_RELEASE) {
                                camera.zoom(false);
                        } else if (::glfwGetKey(win.getWindow(), GLFW_KEY_D) != GLFW_RELEASE) {
                                const std::string filename = std::format("{}_{:04d}.ply", std::filesystem::path(this->input_file_).stem().string(),count++);
                                glfwSetWindowTitle(win.getWindow(), std::format("Saved to {}" ,filename).data());
                                save_depth_points(filename);
                                glfwSetWindowTitle(win.getWindow(), std::format("Saved to {} done.",filename).data());
                        }
                }
                return true;
        }
};
#endif //MI_VIEWER_PROGRAM_HPP
