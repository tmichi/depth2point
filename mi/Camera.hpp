/**
 * @file Camera.hpp
 * @author Takashi Michikawa <tmichi@me.com>
 * @copyright (c) 2007 -  Takashi Michikawa
 * Released under the MIT license
 * https://opensource.org/licenses/mit-license.php
 */
#ifndef MI4_CAMERA_HPP
#define MI4_CAMERA_HPP 1
#if defined WIN32
#define _USE_MATH_DEFINES 1
#endif // if
#include <cmath>
#include <Eigen/Dense>

namespace mi {
        class Camera {
        public:
                Camera() : rotation_(Eigen::Quaterniond::Identity()), center_(Eigen::Vector3d::Zero()), dist_(0), radius_(100), fov_(40), scale_(0.9) {
                        this->init(Eigen::Vector3d(-100, -100, -100), Eigen::Vector3d(100, 100, 100));
                }
                Camera(const Camera &that) = default;

                Camera(Camera &&that) = default;

                Camera &operator=(const Camera &that) = default;

                Camera &operator=(Camera &&that) = default;

                ~Camera() = default;

                void init(const Eigen::Vector3d &bmin, const Eigen::Vector3d &bmax) {
                        this->rotation_ = Eigen::Quaterniond::Identity();
                        this->center_ = (bmin + bmax) * 0.5;
                        this->radius_ = (bmin - bmax).norm() * 0.5;
                        this->dist_ = this->radius_ * 1.0 / std::sin(this->fov_ / 360.0 * M_PI);
                }

                void init(const Eigen::Vector3d &center, const double radius, const double dist) {
                        this->rotation_ = Eigen::Quaterniond::Identity();
                        this->center_ = center;
                        this->radius_ = radius;
                        this->dist_ = dist;
                }

                void getLookAt(Eigen::Vector3d &eye, Eigen::Vector3d &center, Eigen::Vector3d &up) {
                        const auto r = this->rotation_.toRotationMatrix();
                        center = this->center_;
                        eye = r * Eigen::Vector3d(0, 0, this->dist_) + center;
                        up = r * Eigen::Vector3d(0, 1, 0);
                }

                void setLookAt(const Eigen::Vector3d &eye, const Eigen::Vector3d &center, const Eigen::Vector3d &up) {
                        this->center_ = center;
                        this->dist_ = (eye - center).norm();
                        this->radius_ = this->dist_;
                        Eigen::Matrix3d x, y;
                        x << up.cross(eye - center), up, eye - center;
                        y << Eigen::Vector3d::UnitX(), Eigen::Vector3d::UnitY(), Eigen::Vector3d::UnitZ() * this->dist_;
                        this->rotation_ = Eigen::Quaterniond(x * y.inverse());
                }

                void zoom(bool isUp) {
                        this->dist_ *= isUp ? 0.99 : 1.0 / 0.99;
                }

                void getZNearFar(double &zNear, double &zFar) {
                        zNear = std::max(0.00001, this->dist_ - this->radius_);
                        zFar = this->dist_ + this->radius_;
                }
                
                std::tuple<double, double> getZNearFar () const {
                        return {std::max(0.0001, this->dist_ - this->radius_), this->dist_ + this->radius_};
                }

                double getFov() const {
                        return this->fov_;
                }

                inline Camera& rotate(const std::tuple<double, double>& oldp, const std::tuple<double, double>& newp) {
                        auto project_onto_sphere = [radius = this->scale_](const std::tuple<double, double> p) {
                                Eigen::Vector3d result(std::get<0>(p), std::get<1>(p), 0);
                                const double d = radius * radius - result.squaredNorm();
                                if (d > 0) {
                                        result.z() = std::sqrt(d);
                                } else {
                                        result *= radius / result.norm();
                                }
                                return result;
                        };
                        this->rotation_ *= Eigen::Quaterniond::FromTwoVectors(project_onto_sphere(newp), project_onto_sphere(oldp));
                        return *this;
                }
                inline Camera& rotate(const double oldx, const double oldy, const double newx, const double newy) {
                        return this->rotate({oldx, oldy}, {newx, newy});
                }
                /**
                 * @brief Rotate by axis and angle.
                 * @param [in] axis Axis of rotation.
                 * @param [in] angle Rotation angle [rad].
                 */
                inline Camera& rotate(const Eigen::Vector3d &axis, const double angle) {
                        this->rotation_ *= Eigen::Quaterniond(Eigen::AngleAxisd(angle, axis));
                        return *this;
                }

                /**
                 * @brief Get radius of virtual sphere.
                 */
                [[nodiscard]] inline double getRadius() const {
                        return this->radius_;
                }
        private:
                Eigen::Quaterniond rotation_;        ///< rotation
                Eigen::Vector3d center_;        ///< center point
                double dist_;                        ///< distance between eye-center.
                double radius_;                ///< radius of bounding sphere.
                double fov_;                        ///< field-of-view angle
                double scale_;
        };
}
#endif