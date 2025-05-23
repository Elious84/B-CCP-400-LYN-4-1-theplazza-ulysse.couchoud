/*
** EPITECH PROJECT, 2025
** B-CCP-400-LYN-4-1-theplazza-ulysse.couchoud
** File description:
** Serialization
*/

#ifndef SERIALIZATION_HPP_
#define SERIALIZATION_HPP_

#pragma once
#include <sstream>
#include <string>

template<typename T> class Serializable {
public:
    virtual ~Serializable() = default;
    virtual std::string pack() const = 0;
    virtual void unpack(const std::string &data) = 0;
};

// Message types for IPC communication
enum class MessageType {
    PIZZA_ORDER = 1,
    PIZZA_READY = 2,
    STATUS_REQUEST = 3,
    STATUS_RESPONSE = 4,
    SHUTDOWN = 5
};

class Message : public Serializable<Message> {
public:
    Message(MessageType type = MessageType::PIZZA_ORDER,
        const std::string &payload = "")
        : _type(type), _payload(payload)
    {
    }

    MessageType getType() const
    {
        return _type;
    }
    std::string getPayload() const
    {
        return _payload;
    }

    void setType(MessageType type)
    {
        _type = type;
    }
    void setPayload(const std::string &payload)
    {
        _payload = payload;
    }

    std::string pack() const override
    {
        std::ostringstream oss;
        oss << static_cast<int>(_type) << "|" << _payload;
        return oss.str();
    }

    void unpack(const std::string &data) override
    {
        std::istringstream iss(data);
        std::string typeStr;

        if (std::getline(iss, typeStr, '|')) {
            _type = static_cast<MessageType>(std::stoi(typeStr));
            std::getline(iss, _payload);
        }
    }

private:
    MessageType _type;
    std::string _payload;
};

#endif /* !SERIALIZATION_HPP_ */
