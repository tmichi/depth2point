/**
 * @file Projector.hpp
 * @brief
 * @author Takashi Michikawa <tmichi@me.com>
 * @copyright (c) 2017  Takashi Michikawa
 * Released under the MIT license
 * https://opensource.org/licenses/mit-license.php
 */

#ifndef MI_PROJECTOR_HPP
#define MI_PROJECTOR_HPP 1

#include <array>
#include <memory>
#include <Eigen/Dense>

namespace mi {
        class Projector {
        private:
                using map_mat = Eigen::Map<Eigen::Matrix4d>;

                Projector(const Projector &that) = delete;

                Projector(Projector &&that) = delete;

                void operator=(const Projector &that) = delete;

                void operator=(Projector &&that) = delete;

        public:
                explicit Projector(const Eigen::Matrix4d &modelview, const Eigen::Matrix4d &projection, const std::array<int, 4> &vp) : matrix_(projection * modelview), matrix_inv_((projection * modelview).inverse()), vp_(vp) {}

                ~Projector() = default;

                Eigen::Vector2d project(const Eigen::Vector3d &p, double *depth) const {
                        if ( const auto p0 = this->matrix_ * p.homogeneous() ; std::numeric_limits<double>::epsilon() <= std::fabs(p0.w())) {
                                auto result = 0.5 * (Eigen::Vector3d(1,1) + p0.hnormalized());
                                *depth = result.z();
                                return {this->vp_[0] + this->vp_[2] * result.x(), this->vp_[1] + this->vp_[3] * result.y()};
                        }
                        else {
                                *depth = 0;
                                return Eigen::Vector2d(0, 0);
                        }
                }

                Eigen::Vector3d unproject(const Eigen::Vector2d &wp, const double depth) const {
                        return (this->matrix_inv_ * Eigen::Vector4d((wp.x() - this->vp_[0]) * 2 / this->vp_[2] - 1.0,
                                                                    (wp.y() - this->vp_[1]) * 2 / this->vp_[3] - 1.0,
                                                                    2 * depth - 1.0,
                                                                    1.0)).hnormalized();
                }

        private:
                const Eigen::Matrix4d matrix_;
                const Eigen::Matrix4d matrix_inv_;
                const std::array<int, 4> vp_;
        };
}
#endif// MI_PROJECTOR_HPP
