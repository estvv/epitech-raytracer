/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Object
*/

#include "Object.hpp"

// Constructors
RayTracer::Parsing::Object::Object(libconfig::Setting &setting) : _setting(setting)
{
}

RayTracer::Parsing::Object::operator int(void) const
{
    if (this->_setting.getType() == libconfig::Setting::TypeInt)
        return this->_setting;
    throw RayTracer::Errors::BadTypeError(this->_setting.getPath(), "int");
}

RayTracer::Parsing::Object::operator double(void) const
{
    if (this->_setting.getType() == libconfig::Setting::TypeFloat)
        return this->_setting;
    throw RayTracer::Errors::BadTypeError(this->_setting.getPath(), "double");
}

RayTracer::Parsing::Object::operator bool(void) const
{
    if (this->_setting.getType() == libconfig::Setting::TypeBoolean)
        return this->_setting;
    throw RayTracer::Errors::BadTypeError(this->_setting.getPath(), "bool");
}

RayTracer::Parsing::Object::operator std::string(void) const
{
    if (this->_setting.getType() == libconfig::Setting::TypeString)
        return this->_setting;
    throw RayTracer::Errors::BadTypeError(this->_setting.getPath(), "string");
}

RayTracer::Color RayTracer::Parsing::Object::asColor(const std::string &kr, const std::string &kg, const std::string &kb) const
{
    try {
        double r = this->_setting.lookup(kr.c_str());
        double g = this->_setting.lookup(kg.c_str());
        double b = this->_setting.lookup(kb.c_str());

        return RayTracer::Color(r, g, b);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Point2D RayTracer::Parsing::Object::asPoint2D(const std::string &kx, const std::string &ky) const
{
    try {
        double x = this->_setting.lookup(kx.c_str());
        double y = this->_setting.lookup(ky.c_str());

        return RayTracer::Math::Point2D(x, y);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Point3D RayTracer::Parsing::Object::asPoint3D(const std::string &kx, const std::string &ky, const std::string &kz) const
{
    try {
        double x = this->_setting.lookup(kx.c_str());
        double y = this->_setting.lookup(ky.c_str());
        double z = this->_setting.lookup(kz.c_str());

        return RayTracer::Math::Point3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Vector3D RayTracer::Parsing::Object::asVector3D(const std::string &kx, const std::string &ky, const std::string &kz) const
{
    try {
        double x = this->_setting.lookup(kx.c_str());
        double y = this->_setting.lookup(ky.c_str());
        double z = this->_setting.lookup(kz.c_str());

        return RayTracer::Math::Vector3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

// Methods
libconfig::Setting &RayTracer::Parsing::Object::get(void)
{
    return this->_setting;
}

RayTracer::Parsing::Object RayTracer::Parsing::Object::get(const std::string &key)
{
    if (!this->_setting.exists(key))
        throw RayTracer::Errors::MissingAttributeError(key);
    return Object(this->_setting.lookup(key));
}

int RayTracer::Parsing::Object::length(void) const
{
    return this->_setting.getLength();
}
