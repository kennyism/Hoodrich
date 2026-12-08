#pragma once

class IGameEvent {
	public:
		virtual ~IGameEvent() {};
		virtual const char* GetName() const = 0;	// get event name

		virtual bool  IsReliable() const = 0; // if event handled reliable
		virtual bool  IsLocal() const = 0; // if event is never networked
		virtual bool  IsEmpty(const char* keyName = 0) = 0; // check if data field exists

		// Data access
		virtual bool  GetBool(const char* keyName = 0, bool defaultValue = false) = 0;
		virtual int   GetInt(const char* keyName = 0, int defaultValue = 0) = 0;
		virtual float GetFloat(const char* keyName = 0, float defaultValue = 0.0f) = 0;
		virtual const char* GetString(const char* keyName = 0, const char* defaultValue = "") = 0;

		virtual void SetBool(const char* keyName, bool value) = 0;
		virtual void SetInt(const char* keyName, int value) = 0;
		virtual void SetFloat(const char* keyName, float value) = 0;
		virtual void SetString(const char* keyName, const char* value) = 0;
};