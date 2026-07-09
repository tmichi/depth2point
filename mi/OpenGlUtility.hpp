/**
 * @file OpenGlUtility.hpp
 * @brief
 * @author Takashi Michikawa <michikawa@acm.org>
 * @copyright (c) 2018 -  Takashi Michikawa
 * Released under the MIT license
 * https://opensource.org/licenses/mit-license.php
 */
#ifndef MI_OPENGLUTILITY_HPP
#define MI_OPENGLUTILITY_HPP 1
#include <cassert>
#include <vector>
#include <Eigen/Dense>
#if defined(__APPLE__)
#include <OpenGL/gl.h>
#else
#if       defined(WIN32) || defined(_WIN32) || defined(__WIN32__)
#include  <windows.h>
#pragma   comment(lib, "opengl32.lib")
#endif
#include <GL/gl.h>
#endif
namespace mi {
        class OpenGlUtility {
        public:
                static void lookAt(const Eigen::Vector3d &eye, const Eigen::Vector3d &center, const Eigen::Vector3d &up) {
                        const auto forward = (center - eye).normalized();
                        const auto side = forward.cross(up).normalized();
                        const auto upv = side.cross(forward).normalized();
                        Eigen::Matrix4d matrix;
                        matrix << ( Eigen::Matrix3d() << side ,upv, -forward).finished().transpose(), Eigen::Vector3d(0,0,0), Eigen::Vector3d::Zero().transpose(), 1 ;
                        ::glMultMatrixd(matrix.data());
                        ::glTranslated(-eye.x(), -eye.y(), -eye.z());
                }

                static void perspective(const double fov, const double aspect, const double znear, const double zfar) {
                        assert(znear - zfar != 0);
                        const double f = 1.0 / std::tan(0.5 * fov * M_PI / 180.0);
                        std::array<double, 16> m = { f / aspect, 0, 0, 0, 0, f , 0, 0, 0, 0, (zfar + znear) / (znear - zfar),  -1.0,0, 0,  2.0 * zfar * znear / (znear - zfar), 0};
                        ::glMultMatrixd(m.data());
                }

                static void ortho(const double left, const double right, const double bottom, const double top, const double znear, const double zfar) {
                        ::glOrtho(left, right, bottom, top, znear, zfar);
                }

                static void ortho2d(const double left, const double right, const double bottom, const double top) {
                        ::glOrtho(left, right, bottom, top, -1, 1);
                }
        };
}
#endif //MI_OPENGLUTILITY_HPP
