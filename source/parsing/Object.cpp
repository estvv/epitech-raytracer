/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** Object
*/

// Headers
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

RayTracer::Parsing::Object::operator Color(void) const
{
    try {
        double r = this->_setting.lookup("r");
        double g = this->_setting.lookup("g");
        double b = this->_setting.lookup("b");

        return RayTracer::Color(r, g, b);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Parsing::Object::operator Math::Point3D(void) const
{
    try {
        double x = this->_setting.lookup("x");
        double y = this->_setting.lookup("y");
        double z = this->_setting.lookup("z");

        return RayTracer::Math::Point3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Parsing::Object::operator Math::Vector3D(void) const
{
    try {
        double x = this->_setting.lookup("x");
        double y = this->_setting.lookup("y");
        double z = this->_setting.lookup("z");

        return RayTracer::Math::Vector3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Parsing::Object::operator Math::Axis(void) const
{
    try {
        std::string axis = this->_setting;

        if (axis == "x") {
            return RayTracer::Math::Axis::X;
        } else if (axis == "y") {
            return RayTracer::Math::Axis::Y;
        } else if (axis == "z") {
            return RayTracer::Math::Axis::Z;
        }
        throw RayTracer::Errors::MissingAttributeError("");
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Color RayTracer::Parsing::Object::asColor(void) const
{
    try {
        double r = this->_setting.lookup("r");
        double g = this->_setting.lookup("g");
        double b = this->_setting.lookup("b");

        return RayTracer::Color(r, g, b);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Color RayTracer::Parsing::Object::asColor(const std::string &kr, const std::string &kg, const std::string &kb) const
{
    try {
        double r = this->_setting.lookup(kr);
        double g = this->_setting.lookup(kg);
        double b = this->_setting.lookup(kb);

        return RayTracer::Color(r, g, b);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Point2D RayTracer::Parsing::Object::asPoint2D(void) const
{
    try {
        double x = this->_setting.lookup("x");
        double y = this->_setting.lookup("y");

        return RayTracer::Math::Point2D(x, y);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Point2D RayTracer::Parsing::Object::asPoint2D(const std::string &kx, const std::string &ky) const
{
    try {
        double x = this->_setting.lookup(kx);
        double y = this->_setting.lookup(ky);

        return RayTracer::Math::Point2D(x, y);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Point3D RayTracer::Parsing::Object::asPoint3D(void) const
{
    try {
        double x = this->_setting.lookup("x");
        double y = this->_setting.lookup("y");
        double z = this->_setting.lookup("z");

        return RayTracer::Math::Point3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Point3D RayTracer::Parsing::Object::asPoint3D(const std::string &kx, const std::string &ky, const std::string &kz) const
{
    try {
        double x = this->_setting.lookup(kx);
        double y = this->_setting.lookup(ky);
        double z = this->_setting.lookup(kz);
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
        double x = this->_setting.lookup(kx);
        double y = this->_setting.lookup(ky);
        double z = this->_setting.lookup(kz);

        return RayTracer::Math::Vector3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

RayTracer::Math::Vector3D RayTracer::Parsing::Object::asVector3D(void) const
{
    try {
        double x = this->_setting.lookup("x");
        double y = this->_setting.lookup("y");
        double z = this->_setting.lookup("z");

        return RayTracer::Math::Vector3D(x, y, z);
    } catch (const libconfig::SettingNotFoundException &e) {
        throw RayTracer::Errors::MissingAttributeError(std::string(e.getPath()));
    } catch (const libconfig::SettingTypeException &e) {
        throw RayTracer::Errors::BadTypeError(std::string(e.getPath()), "double");
    }
}

std::map<std::string, RayTracer::Parsing::Object> RayTracer::Parsing::Object::asGroup(void) const
{
    std::map<std::string, Object> m;

    for (int i = 0; i < _setting.getLength(); i++)
        m.emplace(std::string(this->_setting[i].getName()), Object(this->_setting[i]));
    return m;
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

std::vector<std::pair<std::string, RayTracer::Parsing::Object>> RayTracer::Parsing::Object::getProperties(void) const
{
    std::vector<std::pair<std::string, Object>> properties;

    for (int i = 0; i < this->_setting.getLength(); ++i) {
        libconfig::Setting &child = _setting[i];
        const char *name = child.getName();

        properties.emplace_back(std::make_pair(std::string(name), Object(child)));
    }
    return properties;
}

libconfig::Setting::Type RayTracer::Parsing::Object::getType(void) const
{
    return this->_setting.getType();
}

int RayTracer::Parsing::Object::length(void) const
{
    return this->_setting.getLength();
}
