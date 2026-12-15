#include "Cacao/Platform/Input.hpp"
#include "Cacao/Core/Event.hpp"
#include "Cacao/Core/EventManager.hpp"
#include "Cacao/Core/Exceptions.hpp"
#include "Cacao/Core/Log.hpp"
#include "Core-Private/SingletonGet.hpp"
#include "Core-Private/ImplAccessor.hpp"
#include "Platform-Private/Input.impl.hpp"

#include <unordered_map>

namespace Cacao {
	CACAOST_GET(Input)

	Input::Input() {
		//Create implementation pointer
		impl = std::make_unique<Impl>();

		//Setup event consumer objects
		impl->mouseMove = EventConsumer([](Event& e) {
			DataEvent<glm::dvec2>& mme = static_cast<DataEvent<glm::dvec2>&>(e);
			IMPL(Input).cursorPosLive = mme.GetData();
		});
		impl->mouseButtonPress = EventConsumer([](Event& e) {
			DataEvent<unsigned int>& mbpe = static_cast<DataEvent<unsigned int>&>(e);
			if(mbpe.GetData() == UINT32_MAX) return;
			if(Engine::Get().GetRuntimeConfig().verboseInputLogging) Logger::Engine(Logger::Level::Trace) << "Button " << mbpe.GetData() << " pressed";
			IMPL(Input).mouseLive.at(mbpe.GetData()) = true;
		});
		impl->mouseButtonRelease = EventConsumer([](Event& e) {
			DataEvent<unsigned int>& mbre = static_cast<DataEvent<unsigned int>&>(e);
			if(mbre.GetData() == UINT32_MAX) return;
			if(Engine::Get().GetRuntimeConfig().verboseInputLogging) Logger::Engine(Logger::Level::Trace) << "Button " << mbre.GetData() << " released";
			IMPL(Input).mouseLive.at(mbre.GetData()) = false;
		});
		impl->keyDown = EventConsumer([](Event& e) {
			DataEvent<unsigned int>& kde = static_cast<DataEvent<unsigned int>&>(e);
			if(kde.GetData() == UINT32_MAX) return;
			if(Engine::Get().GetRuntimeConfig().verboseInputLogging) Logger::Engine(Logger::Level::Trace) << "Key " << kde.GetData() << " pressed";
			IMPL(Input).keysLive.at(kde.GetData()) = true;
		});
		impl->keyUp = EventConsumer([](Event& e) {
			DataEvent<unsigned int>& kue = static_cast<DataEvent<unsigned int>&>(e);
			if(kue.GetData() == UINT32_MAX) return;
			if(Engine::Get().GetRuntimeConfig().verboseInputLogging) Logger::Engine(Logger::Level::Trace) << "Key " << kue.GetData() << " released";
			IMPL(Input).keysLive.at(kue.GetData()) = false;
		});

		//Register consumers
		EventManager::Get().SubscribeConsumer("MouseMove", impl->mouseMove);
		EventManager::Get().SubscribeConsumer("MousePress", impl->mouseButtonPress);
		EventManager::Get().SubscribeConsumer("MouseRelease", impl->mouseButtonRelease);
		EventManager::Get().SubscribeConsumer("KeyUp", impl->keyUp);
		EventManager::Get().SubscribeConsumer("KeyDown", impl->keyDown);

		//Lists of all keys and buttons (important)
		constexpr std::array<unsigned int, 103> allKeys {{CACAO_KEY_ENTER,
			CACAO_KEY_ESCAPE,
			CACAO_KEY_BACKSPACE,
			CACAO_KEY_TAB,
			CACAO_KEY_SPACE,
			CACAO_KEY_APOSTROPHE,
			CACAO_KEY_COMMA,
			CACAO_KEY_MINUS,
			CACAO_KEY_EQUALS,
			CACAO_KEY_PERIOD,
			CACAO_KEY_SLASH,
			CACAO_KEY_0,
			CACAO_KEY_1,
			CACAO_KEY_2,
			CACAO_KEY_3,
			CACAO_KEY_4,
			CACAO_KEY_5,
			CACAO_KEY_6,
			CACAO_KEY_7,
			CACAO_KEY_8,
			CACAO_KEY_9,
			CACAO_KEY_SEMICOLON,
			CACAO_KEY_LEFT_BRACKET,
			CACAO_KEY_RIGHT_BRACKET,
			CACAO_KEY_BACKSLASH,
			CACAO_KEY_GRAVE_ACCENT,
			CACAO_KEY_A,
			CACAO_KEY_B,
			CACAO_KEY_C,
			CACAO_KEY_D,
			CACAO_KEY_E,
			CACAO_KEY_F,
			CACAO_KEY_G,
			CACAO_KEY_H,
			CACAO_KEY_I,
			CACAO_KEY_J,
			CACAO_KEY_K,
			CACAO_KEY_L,
			CACAO_KEY_M,
			CACAO_KEY_N,
			CACAO_KEY_O,
			CACAO_KEY_P,
			CACAO_KEY_Q,
			CACAO_KEY_R,
			CACAO_KEY_S,
			CACAO_KEY_T,
			CACAO_KEY_U,
			CACAO_KEY_V,
			CACAO_KEY_W,
			CACAO_KEY_X,
			CACAO_KEY_Y,
			CACAO_KEY_Z,
			CACAO_KEY_CAPS_LOCK,
			CACAO_KEY_F1,
			CACAO_KEY_F2,
			CACAO_KEY_F3,
			CACAO_KEY_F4,
			CACAO_KEY_F5,
			CACAO_KEY_F6,
			CACAO_KEY_F7,
			CACAO_KEY_F8,
			CACAO_KEY_F9,
			CACAO_KEY_F10,
			CACAO_KEY_F11,
			CACAO_KEY_F12,
			CACAO_KEY_PRINT_SCREEN,
			CACAO_KEY_SCROLL_LOCK,
			CACAO_KEY_PAUSE,
			CACAO_KEY_INSERT,
			CACAO_KEY_DELETE,
			CACAO_KEY_HOME,
			CACAO_KEY_PAGE_UP,
			CACAO_KEY_END,
			CACAO_KEY_PAGE_DOWN,
			CACAO_KEY_RIGHT,
			CACAO_KEY_LEFT,
			CACAO_KEY_DOWN,
			CACAO_KEY_UP,
			CACAO_KEY_NUM_LOCK,
			CACAO_KEY_KP_DIVIDE,
			CACAO_KEY_KP_MULTIPLY,
			CACAO_KEY_KP_MINUS,
			CACAO_KEY_KP_PLUS,
			CACAO_KEY_KP_ENTER,
			CACAO_KEY_KP_1,
			CACAO_KEY_KP_2,
			CACAO_KEY_KP_3,
			CACAO_KEY_KP_4,
			CACAO_KEY_KP_5,
			CACAO_KEY_KP_6,
			CACAO_KEY_KP_7,
			CACAO_KEY_KP_8,
			CACAO_KEY_KP_9,
			CACAO_KEY_KP_0,
			CACAO_KEY_KP_PERIOD,
			CACAO_KEY_LEFT_CONTROL,
			CACAO_KEY_LEFT_SHIFT,
			CACAO_KEY_LEFT_ALT,
			CACAO_KEY_LEFT_SUPER,
			CACAO_KEY_RIGHT_CONTROL,
			CACAO_KEY_RIGHT_SHIFT,
			CACAO_KEY_RIGHT_ALT,
			CACAO_KEY_RIGHT_SUPER}};

		constexpr std::array<unsigned int, 3> allButtons {{CACAO_BUTTON_LEFT, CACAO_BUTTON_MIDDLE, CACAO_BUTTON_RIGHT}};

		//Fill maps
		for(unsigned int key : allKeys) {
			impl->keysLive.insert_or_assign(key, false);
			impl->keysFrozen.insert_or_assign(key, false);
		}
		for(unsigned int button : allButtons) {
			impl->mouseLive.insert_or_assign(button, false);
			impl->mouseFrozen.insert_or_assign(button, false);
		}
	}

	Input::~Input() {}

	void Input::FreezeInputState() {
		//Sync cursor position
		if(impl->cursorPosFrozen != impl->cursorPosLive) {
			if(Engine::Get().GetRuntimeConfig().verboseInputLogging) Logger::Engine(Logger::Level::Trace) << "MOUSE @ " << impl->cursorPosLive.x << ", " << impl->cursorPosLive.y;
			impl->cursorPosFrozen = impl->cursorPosLive;
		}

		//Sync mouse and keyboard state
		//We don't do a comparison here as we do above because that would be more expensive than necessary
		impl->keysFrozen = impl->keysLive;
		impl->mouseFrozen = impl->mouseLive;
	}

	glm::dvec2 Input::GetCursorPos() {
		return impl->cursorPosFrozen;
	}

	bool Input::IsKeyPressed(unsigned int key) {
		Check<NonexistentValueException>(impl->keysFrozen.contains(key), "Invalid keycode provided for input state request!");
		return impl->keysFrozen[key];
	}

	bool Input::IsMouseButtonPressed(unsigned int button) {
		Check<NonexistentValueException>(impl->mouseFrozen.contains(button), "Invalid mouse button provided for input state request!");
		return impl->mouseFrozen[button];
	}
}