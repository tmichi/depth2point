/**
 * @file PlyParser.hpp
 * @brief
 * @author Takashi Michikawa <tmichi@me.com>
 * @copyright (c) 2020  Takashi Michikawa
 * Released under the MIT license
 * https://opensource.org/licenses/mit-license.php
 */

#ifndef MI_PLY_PARSER_HPP
#define MI_PLY_PARSER_HPP 1
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Weverything"
#include <Eigen/Dense>
#pragma GCC diagnostic pop

#include <sstream>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <any>
#include <memory>
#include <typeinfo>
#include <tuple>
#include "sto.hpp"
#include "tokenize.hpp"
namespace mi {
        class ply_property_base {
        private:
                std::string key_;
                std::string type_; // element type
        protected:
                std::vector <double> elements_;
                std::vector <size_t> indices_;
        public:
                explicit ply_property_base(const std::string &key, const std::string &type) : key_(key), type_(type) {}

                virtual ~ply_property_base() = default;

                virtual void parse(std::istream &in, const bool is_binary = false) = 0;

                std::string get_key() const {
                        return this->key_;
                }

                template<typename T>
                std::vector <T> get() const {
                        std::vector <T> result;
                        std::transform(this->elements_.begin(), this->elements_.end(), std::back_inserter(result), [](const auto& v){return T(v);});
                        return result;
                };

                template<typename T>
                std::vector <std::vector<T>> getArray() const {
                        std::vector <std::vector<T>> result;
                        for (size_t i = 0; i < this->indices_.size() - 1; ++i) {
                                result.push_back(std::vector<T>());
                                for (size_t j = this->indices_[i]; j < this->indices_[i + 1]; ++j) {
                                        result.rbegin()->push_back(T(this->elements_[j]));
                                }
                        }
                        return result;
                };

                virtual bool isList(void) const {
                        return !this->indices_.empty();
                }

        protected:
                inline std::string get_type_string(const std::string &str) {
                        static std::map <std::string, std::string> type = {{typeid(int8_t).name(),   "char"},
                                                                           {typeid(uint8_t).name(),  "uchar"},
                                                                           {typeid(int16_t).name(),  "short"},
                                                                           {typeid(uint16_t).name(), "ushort"},
                                                                           {typeid(int32_t).name(),  "int"},
                                                                           {typeid(uint32_t).name(), "uint"},
                                                                           {typeid(float).name(),    "float"},
                                                                           {typeid(double).name(),   "double"}};
                        return type[str];
                }
        };

        template<typename T>
        class ply_property : public ply_property_base {
        public:
                ply_property(const std::string &key) : ply_property_base(key, typeid(T).name()) {}

                virtual void parse(std::istream &in, const bool is_binary = false) {
                        if (is_binary) {
                                T value;
                                in.read(reinterpret_cast<char *> ( &value ), sizeof(T));
                                std::cerr<<"$"<<" "<<this->get_key()<<":"<<value<<" "<<in.tellg()<<std::endl;
                                this->elements_.push_back(value);
                        } else {
                                double v;
                                in >> v;
                                this->elements_.push_back(v);
                        }
                }
        };

        template<typename S, typename T>
        class ply_list_property : public ply_property_base {
        public:
                ply_list_property(const std::string &key) : ply_property_base(key, typeid(T).name()) {
                        this->indices_.push_back(0);
                }

                ~ply_list_property() = default;

                void parse(std::istream &in, const bool is_binary = false) override {
                        std::vector <T> result;
                        if (is_binary) {
                                S n;
                                in.read(reinterpret_cast<char *> ( &n ), sizeof(S));
                                result.assign(size_t(n), T());
                                for (auto &v : result) {
                                        in.read(reinterpret_cast<char *> (&v), sizeof(T));
                                }
                        } else { //ascii
                                std::string buffer;
                                in >> buffer;
                                S n = mi::sto<S>(buffer);
                                result.assign(size_t(n), 0);
                                for (auto &&v : result) {
                                        in >> buffer;
                                        v = mi::sto<T>(buffer);
                                }
                        }
                        this->elements_.insert(this->elements_.end(), result.begin(), result.end());
                        this->indices_.push_back(this->elements_.size());
                }
        };


        class ply_property_set {
        protected:
                size_t nelem_; //要素数
                std::string element_type_;
                std::vector <std::shared_ptr<ply_property_base>> properties_;
                std::set <std::string> property_names_;
        public:
                ply_property_set(const size_t nelem, const std::string &element_type, const std::initializer_list <std::string> &propname) : nelem_(nelem), element_type_(element_type),
                                                                                                                                             property_names_(propname) {}

                virtual ~ply_property_set() = default;

                void parse(std::istream &fin, const bool is_binary) const {
                        for (size_t i = 0; i < this->nelem_; ++i) {
                                for (auto &p : this->properties_) {
                                        p->parse(fin, is_binary);
                                }
                        }
                }

                ply_property_set &addExtraProperty(const std::string &key) {
                        this->property_names_.insert(key);
                        return *this;
                }

                template<typename S>
                inline bool create_list_property2(const std::string &type, const std::string &key) {
                        if (type == "uchar") {
                                return this->create_list_property_object<S, uint8_t>(key);
                        } else if (type == "char") {
                                return this->create_list_property_object<S, char>(key);
                        } else if (type == "ushort") {
                                return this->create_list_property_object<S, uint16_t>(key);
                        } else if (type == "short") {
                                return this->create_list_property_object<S, int16_t>(key);
                        } else if (type == "uint") {
                                return this->create_list_property_object<S, uint32_t>(key);
                        } else if (type == "int") {
                                return this->create_list_property_object<S, int32_t>(key);
                        } else if (type == "float") {
                                return this->create_list_property_object<S, float>(key);
                        } else if (type == "double") {
                                return this->create_list_property_object<S, double>(key);
                        } else {
                                return false;
                        }
                }

                bool create_list_property(const std::string &type0, const std::string &type1, const std::string &key) {

                        if (type0 == "uchar") {
                                return this->create_list_property2<uint8_t>(type1, key);
                        } else if (type0 == "char") {
                                return this->create_list_property2<int8_t>(type1, key);
                        } else if (type0 == "ushort") {
                                return this->create_list_property2<uint16_t>(type1, key);
                        } else if (type0 == "short") {
                                return this->create_list_property2<int16_t>(type1, key);
                        } else if (type0 == "uint") {
                                return this->create_list_property2<uint32_t>(type1, key);
                        } else if (type0 == "int") {
                                return this->create_list_property2<int32_t>(type1, key);
                        } else {
                                return false;
                        }
                }

                bool create_property(const std::string &type, const std::string &key) {
                        if (type == "uchar") {
                                return this->create_property_object<uint8_t>(key);
                        } else if (type == "char") {
                                return this->create_property_object<int8_t>(key);
                        } else if (type == "ushort") {
                                return this->create_property_object<uint16_t>(key);
                        } else if (type == "short") {
                                return this->create_property_object<int16_t>(key);
                        } else if (type == "uint") {
                                return this->create_property_object<uint32_t>(key);
                        } else if (type == "int") {
                                return this->create_property_object<int32_t>(key);
                        } else if (type == "float") {
                                return this->create_property_object<float>(key);
                        } else if (type == "double") {
                                return this->create_property_object<double>(key);
                        } else {
                                return false;
                        }
                }

                template<typename T>
                std::vector <T> get(const std::string &key) const {
                        for (auto &property : this->properties_) {
                                if (property->get_key() == key) {
                                        return property->get<T>();
                                }
                        }
                        return std::vector<T>(this->nelem_, T());
                }

                template<typename T>
                std::vector <std::vector<T>> getArray(const std::string &key) const {
                        for (auto &property : this->properties_) {
                                if (property->get_key() == key) {
                                        return property->getArray<T>();
                                }
                        }
                        return std::vector < std::vector < T > > (this->nelem_, std::vector<T>());
                }

                size_t num() const {
                        return this->nelem_;
                }

        private:
                template<typename T>
                inline bool create_property_object(const std::string &key) {
                        std::shared_ptr <ply_property_base> p(new ply_property<T>(key));
                        return this->create_object(p);
                }

                template<typename S, typename T>
                inline bool create_list_property_object(const std::string &key) {
                        std::shared_ptr <ply_property_base> p(new ply_list_property<S, T>(key));
                        return this->create_object(p);
                }

                bool create_object(std::shared_ptr <ply_property_base> &base) {
                        if (this->property_names_.find(base->get_key()) == this->property_names_.end()) {
                                throw std::runtime_error("property " + base->get_key() + " is not registered.");
                        } else if (std::any_of(this->properties_.begin(), this->properties_.end(), [key = base->get_key()](const auto &iter) { return iter->get_key() == key; })) {
                                throw std::runtime_error("property " + base->get_key() + " already exists");
                        }
                        this->properties_.push_back(base);
                        return true;
                }
        };

        class ply_face_property_set : public ply_property_set {
        public:
                ply_face_property_set(const size_t n) : ply_property_set(n, "face", {"vertex_indices", "tex_coord", "quality", "red", "green", "blue", "alpha"}) {}
        };

        class ply_edge_property_set : public ply_property_set {
        public:
                ply_edge_property_set(const size_t n) : ply_property_set(n, "edge", {"vertex1", "vertex2", "red", "green", "blue", "alpha", "quality"}) {}
        };

        class ply_vertex_property_set : public ply_property_set {
        public:
                ply_vertex_property_set(const size_t n) : ply_property_set(n, "vertex",
                                                                           {"x", "y", "z", "nx", "ny", "nz", "px", "py", "pz", "texture_u", "texture_v", "red", "green", "blue", "alpha",
                                                                            "quality"}) {}
        };


        class PlyParser {
        private:
                bool check_;
                std::vector <std::shared_ptr<ply_property_set>> property_sets_;
                std::vector <std::string> comments_;
                std::shared_ptr <ply_vertex_property_set> vertex_;
                std::shared_ptr <ply_face_property_set> face_;
                std::shared_ptr <ply_edge_property_set> edge_;
                uint8_t mode_; // 0 : ascii, 1: binary(little), 2: binary(big)
        public:
                PlyParser() : check_(true) {}

                ~PlyParser() {}


                PlyParser &parse(std::istream& in) {
                        try {
                                this->parse_header(in);
                                std::for_each(this->property_sets_.begin(), this->property_sets_.end(), [&in, &mode = this->mode_](const auto &iter) { iter->parse(in, mode != 0); });
                        } catch (std::exception &e) {
                                this->check_ = false;
                                std::cerr << e.what() << std::endl;
                        }
                        return *this;
                }

                PlyParser &parse(const std::string &filename) {
                        std::ifstream fin(filename);
                        return this->parse(fin);
                }

                template<typename T>
                PlyParser &vertex(Eigen::Matrix<T, Eigen::Dynamic, Eigen::Dynamic> &V) {
                        V.resize(Eigen::Index(this->vertex_->num()), 3);
                        V << this->map(this->vget<T>("x")), this->map(this->vget<T>("y")), this->map(this->vget<T>("z"));
                        return *this;
                }

                // spherical parameter
                template<typename T>
                PlyParser &vertex_param(Eigen::Matrix<T, Eigen::Dynamic, Eigen::Dynamic> &VP) {
                        VP.resize(Eigen::Index(this->vertex_->num()), 3);
                        VP << this->map(this->vget<T>("px")), this->map(this->vget<T>("py")), this->map(this->vget<T>("pz"));
                        return *this;
                }

                PlyParser &vertex_normal(Eigen::MatrixXf &VN) {
                        VN.resize(Eigen::Index(this->vertex_->num()), 3);
                        VN << this->map(this->vget<float>("nx")), this->map(this->vget<float>("ny")), this->map(this->vget<float>("nz"));
                        return *this;
                }

                PlyParser &vertex_color(Eigen::MatrixXi &VC) {
                        const auto &A = this->vertex_->get<int>("alpha");
                        const int ch = (A.size() > 0) ? 4 : 3;
                        VC.resize(Eigen::Index(this->vertex_->num()), ch);
                        VC << this->map(this->vget<int>("red")), this->map(this->vget<int>("green")), this->map(this->vget<int>("blue"));
                        if (ch == 4) VC.col(3) << this->map<int>(A);
                        return *this;
                }

                PlyParser &vertex_quality(Eigen::VectorXf &VQ) {
                        VQ = this->map<float>(this->vget<float>("quality"));
                        return *this;
                }

                PlyParser &face_indices(Eigen::MatrixXi &F) {
                        const auto &I = this->face_->getArray<int>("vertex_indices");
                        size_t nf = 0;
                        // N-gon - triangle分割
                        for (size_t i = 0; i < I.size(); ++i) {
                                nf += I[i].size() - 2;
                        }
                        F.resize(Eigen::Index(nf), 3);
                        int count = 0;
                        for (size_t i = 0; i < I.size(); ++i) {
                                for (size_t j = 1; j < I[i].size() - 1; ++j) {
                                        F.row(count) << I[i][0], I[i][j], I[i][j + 1];
                                        ++count;
                                }
                        }
                        return *this;
                }

                bool check() const {
                        return this->check_;
                }

                void parse_header(std::istream &in) {
                        std::string buffer;
                        std::getline(in, buffer);
                        if (buffer != "ply") {
                                throw std::runtime_error("header 'ply' not found");
                        }
                        std::getline(in, buffer);
                        std::map <std::string, uint8_t> formats{{"format ascii 1.0",                0x00},
                                                                {"format binary_little_endian 1.0", 0x01},
                                                                {"format binary_big_endian 1.0",    0x02}};
                        if (this->mode_ = formats[buffer]; formats.find(buffer) == formats.end()) {
                                throw std::runtime_error("wrong format type or not supported.");
                        } else if (this->mode_ == 0x02) {
                                throw std::runtime_error("big endian format not supported.");
                        }

                        ply_property_set *pset = nullptr;
                        while (std::getline(in, buffer)) {
                                std::vector <std::string> tokens;
                                mi::tokenize(buffer, std::back_inserter(tokens));
                                if (tokens.empty()) continue;
                                if (tokens.at(0) == "element") {
                                        const size_t nelem = std::stoull(tokens.at(2));
                                        if (tokens.at(1) == "vertex") {
                                                this->vertex_.reset(new ply_vertex_property_set(nelem));
                                                this->property_sets_.push_back(this->vertex_);
                                        } else if (tokens.at(1) == "edge") {
                                                this->edge_.reset(new ply_edge_property_set(nelem));
                                                this->property_sets_.push_back(this->edge_);
                                        } else if (tokens.at(1) == "face") {
                                                this->face_.reset(new ply_face_property_set(nelem));
                                                this->property_sets_.push_back(this->face_);
                                        } else {
                                                throw std::runtime_error("element format error.");
                                        }
                                        pset = this->property_sets_.back().get();
                                } else if (tokens.at(0) == "property") {
                                        if (pset == nullptr) {
                                                throw std::runtime_error("no element specified");
                                        }
                                        if (tokens.at(1).compare("list") == 0 && tokens.size() >= 5) {
                                                pset->create_list_property(tokens.at(2), tokens.at(3), tokens.at(4));
                                        } else if (tokens.size() >= 3) {
                                                pset->create_property(tokens.at(1), tokens.at(2));
                                        } else {
                                                throw std::runtime_error("parsing property failed.");
                                        }
                                } else if (tokens.at(0) == "comment") {
                                        this->comments_.push_back(buffer);
                                } else if (tokens.at(0) == "end_header") {
                                        break; // 終了
                                } else {
                                        throw std::runtime_error("unknown keyword");
                                }
                        }
                }

                template<typename T>
                inline Eigen::Matrix<T, Eigen::Dynamic, 1> map(const std::vector <T> &value) {
                        return Eigen::Map < Eigen::Matrix < T, Eigen::Dynamic, 1 > > (const_cast<T *>(value.data()), Eigen::Index(value.size()));
                }

                template<typename T>
                inline std::vector <T> vget(const std::string &key) {
                        return const_cast<PlyParser *>(this)->vertex_->get<T>(key);
                }
        };
}
#endif //MI_PLY_PARSER_HPP
