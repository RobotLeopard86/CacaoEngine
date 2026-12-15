#include "Core-Private/ImplAccessor.hpp"
#import "Platform-Private/MacOSTypes.hpp"
#include "Cacao/Core/Exceptions.hpp"
#include "Cacao/Core/EventManager.hpp"
#include "Context.hpp"

#include <AppKit/AppKit.h>
#import <OpenGL/OpenGL.h>

#include <memory>

#include "glad/gl.h"

static std::string err;

@interface CacaoGLView : NSView
@property (nonatomic, strong) NSOpenGLPixelFormat* pixFormat;
@property (nonatomic, strong) NSOpenGLContext* ctx;

+ (GLADapiproc)lookupNSGLSymbol:(const char*)procname;
@end

@implementation CacaoGLView
static CFBundleRef glFramework;

+ (GLADapiproc)lookupNSGLSymbol:(const char*)procname {
	CFStringRef symbolName = CFStringCreateWithCString(kCFAllocatorDefault, procname, kCFStringEncodingASCII);
	GLADapiproc symbol = (GLADapiproc)CFBundleGetFunctionPointerForName(glFramework, symbolName);
	CFRelease(symbolName);
	return symbol;
}

- (instancetype)initWithFrame:(NSRect)frame {
	self = [super initWithFrame:frame];
	if(!self) return nil;

	//No layer needed
	self.wantsLayer = NO;

	//Load OpenGL framework
	glFramework = CFBundleGetBundleWithIdentifier(CFSTR("com.apple.opengl"));
	CFRetain(glFramework);

	//Create OpenGL context
	const NSOpenGLPixelFormatAttribute attrs[] = {
		NSOpenGLPFAOpenGLProfile,
		NSOpenGLProfileVersion4_1Core,
		NSOpenGLPFAAccelerated,
		NSOpenGLPFADoubleBuffer,
		NSOpenGLPFAClosestPolicy,
		NSOpenGLPFADepthSize, 24,
		0};
	self.pixFormat = [[NSOpenGLPixelFormat alloc] initWithAttributes:attrs];
	if(self.pixFormat == nil) {
		err = "Failed to choose pixel format!";
		return nil;
	}
	self.ctx = [[NSOpenGLContext alloc] initWithFormat:self.pixFormat shareContext:nil];
	if(self.ctx == nil) {
		err = "Failed to create OpenGL context!";
		return nil;
	}
	self.ctx.view = self;

	//Ensure that we get the best resolution
	[self.ctx.view setWantsBestResolutionOpenGLSurface:YES];

	//Make context current
	[self.ctx makeCurrentContext];

	//Load remaining OpenGL functions
	int gladResult = gladLoadGL([](const char* pn) { return [CacaoGLView lookupNSGLSymbol:pn]; });
	if(gladResult == 0) {
		err = "Failed to load OpenGL functions!";
		return nil;
	}

	//Enable sRGB rendering
	glEnable(GL_FRAMEBUFFER_SRGB);

	//Yield the context so the GPU manager can have it
	[NSOpenGLContext clearCurrentContext];

	return self;
}

- (void)dealloc {
	//Unload OpenGL framework
	CFRelease(glFramework);

	[super dealloc];
}

@end

namespace Cacao {
	struct Context::Impl {
		CacaoGLView* view;
		EventConsumer resizer;
	};

	Context::Context() {
		impl = std::make_unique<Impl>();

		//Create OpenGL view (which handles context creation stuff) and make it the content view
		err = "";
		impl->view = [[CacaoGLView alloc] initWithFrame:WIN_IMPL(MacOS).win.frame];
		Check<ExternalException>(impl->view != nil, err);
		[WIN_IMPL(MacOS).win setContentView:impl->view];

		//Add resize consumer
		// clang-format off
		impl->resizer = EventConsumer([this](Event& e) {
			Engine::Get().RunTaskOnMainThread([this]() {
				[impl->view.ctx update];
			}).get();
		});
		// clang-format on
		EventManager::Get().SubscribeConsumer("WindowResize", impl->resizer);
	}

	Context::~Context() {
		//Steal the context to make sure it's properly handled
		MakeCurrent();

		//Unsubscribe resizer
		EventManager::Get().UnsubscribeConsumer("WindowResize", impl->resizer);

		//Free OpenGL view
		[WIN_IMPL(MacOS).win setContentView:nil];
		[impl->view release];
	}

	void Context::SetVSync(bool vsync) {
		int swap = vsync ? 1 : 0;
		[impl->view.ctx setValues:&swap forParameter:NSOpenGLContextParameterSwapInterval];
	}

	void Context::SwapBuffers() {
		[impl->view.ctx flushBuffer];
	}

	void Context::MakeCurrent() {
		[impl->view.ctx makeCurrentContext];
	}

	void Context::Yield() {
		[NSOpenGLContext clearCurrentContext];
	}
}