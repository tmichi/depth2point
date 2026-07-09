/**
 * @file PlyComposer.hpp
 * @brief
 * @author Takashi Michikawa <tmichi@me.com>
 * @copyright (c) 2020  Takashi Michikawa
 * Released under the MIT license
 * https://opensource.org/licenses/mit-license.php
 */
#ifndef REPOSITORY_PLYCOMPOSER_HPP
#define REPOSITORY_PLYCOMPOSER_HPP

#include <memory>
#include <fstream>
#include <vector>

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weverything"

#include <Eigen/Dense>

#pragma GCC diagnostic pop

#include "io.hpp"

namespace mi {
        class PlyComposer {
        private:
                bool check_;
                Eigen::MatrixXf *vertex_position_;
                Eigen::MatrixXf *vertex_normal_;
                Eigen::MatrixXi *vertex_color_;
                Eigen::VectorXf *vertex_quality_;
                Eigen::MatrixXi *face_indices_;
        public:
                PlyComposer() : check_(true), vertex_position_(nullptr), vertex_normal_(nullptr),  vertex_color_(nullptr), vertex_quality_(nullptr), face_indices_(nullptr){}

                ~PlyComposer() {}

                PlyComposer &write(const std::string &filename, const bool is_binary = false) {
                        if (std::ofstream fout(filename);!fout || !this->write_header(fout, is_binary)) {
                                this->check_ = false;
                        } else {
                                if (is_binary) {
                                        this->write_body_binary(fout);
                                } else {
                                        this->write_body_ascii(fout);
                                }
                        }
                        return *this;
                }

                PlyComposer &vertex(Eigen::MatrixXf &V) {
                        this->vertex_position_ = &V;
                        return *this;
                }

                PlyComposer &vertex_normal(Eigen::MatrixXf &VN) {
                        this->vertex_normal_ = &VN;
                        return *this;
                }

                PlyComposer &vertex_color(Eigen::MatrixXi &VC) {
                        this->vertex_color_ = &VC;
                        return *this;
                }

                PlyComposer &vertex_quality(Eigen::VectorXf &VQ) {
                        this->vertex_quality_ = &VQ;
                        return *this;
                }

                PlyComposer &face_indices(Eigen::MatrixXi &F) {
                        this->face_indices_ = &F;
                        return *this;
                }

                bool check() {
                        return this->check_;
                }

        private:
                bool write_header(std::ofstream &fout, const bool is_binary) {
                        fout << "ply" << std::endl;
                        if (is_binary) {
                                fout << "format binary_little_endian 1.0" << std::endl;
                        } else {
                                fout << "format ascii 1.0" << std::endl;
                        }
                        if (this->vertex_position_ != nullptr) {
                                fout << "element vertex " << this->vertex_position_->rows() << std::endl;
                                std::vector<std::string> propName = {"x", "y", "z", "nx", "ny", "nz", "red", "green","blue", "alpha"};
                                std::for_each_n(propName.begin(), 3, [&fout](const auto &iter) {
                                        fout << "property float " << iter << std::endl;
                                });
                                if (this->vertex_normal_!= nullptr) {
                                        std::for_each_n(propName.begin() + 3, 3, [&fout](const auto &iter) {
                                                fout << "property float " << iter << std::endl;
                                        });
                                }
                                if (this->vertex_color_!= nullptr) {
                                        std::for_each_n(propName.begin() + 6, this->vertex_color_->cols(),[&fout](const auto &iter) {
                                                fout << "property uchar " << iter << std::endl;
                                        });
                                }
                                if (this->vertex_quality_!= nullptr) {
                                        fout << "property float quality" << std::endl;
                                }
                        } else {
                                return false;
                        }
                        if (this->face_indices_!= nullptr) {
                                fout << "element face " << this->face_indices_->rows() << std::endl;
                                fout << "property list uchar int vertex_indices" << std::endl;
                        }
                        fout << "end_header" << std::endl;
                        return true;
                }

                bool write_body_ascii(std::ofstream &fout) {
                        if (this->vertex_position_!= nullptr) {
                                for (int i = 0; i < this->vertex_position_->rows(); ++i) {
                                        fout << this->vertex_position_->row(i);
                                        if (this->vertex_normal_ != nullptr) {
                                                fout << " " << this->vertex_normal_->row(i);
                                        }
                                        if (this->vertex_color_!= nullptr) {
                                                fout << " " << this->vertex_color_->row(i);
                                        }
                                        if (this->vertex_quality_!= nullptr) {
                                                fout << " " << this->vertex_quality_->row(i);
                                        }
                                        fout << std::endl;
                                }
                                if (this->face_indices_ != nullptr) {
                                        auto rw = this->face_indices_->rowwise();
                                        std::for_each(rw.begin(), rw.end(), [ncols = this->face_indices_->cols(), &fout](const auto& f) {
                                                fout << ncols << " " << f <<std::endl;
                                        });
                                }
                                return true;
                        } else {
                                return false;
                        }
                }

                bool write_body_binary(std::ofstream &fout) {
                        if (this->vertex_position_ != nullptr) {
                                for (Eigen::Index i = 0; i < this->vertex_position_->rows(); ++i) {
                                        mi::fwrite<Eigen::Vector3f>(fout, this->vertex_position_->row(i), 3 * sizeof(float));
                                        if (this->vertex_normal_ != nullptr) {
                                                mi::fwrite<Eigen::Vector3f>(fout, this->vertex_normal_->row(i), 3 * sizeof(float));
                                        }
                                        if (this->vertex_color_ != nullptr) {
                                                mi::fwrite<Eigen::Matrix<uint8_t,3,1>>(fout, this->vertex_color_->row(i).cast<uint8_t>(), this->vertex_color_->cols());
                                        }
                                        if (this->vertex_quality_ != nullptr) {
                                                mi::fwrite(fout, this->vertex_quality_->row(i).data(), sizeof(float));
                                        }
                                }
                                if ( this->face_indices_ != nullptr) {
                                        for (Eigen::Index i = 0; i < this->face_indices_->rows(); ++i) {
                                                mi::fwrite(fout, static_cast<uint8_t>(this->face_indices_->cols()), sizeof(uint8_t));
                                                mi::fwrite(fout, this->face_indices_->row(i).data(), sizeof(int) * size_t(this->face_indices_->cols()));
                                        }
                                }
                                return true;
                        } else {
                                return false;
                        }
                }
        };
}
#endif //REPOSITORY_PLYCOMPOSER_H
