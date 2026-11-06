//
//  AotterTrekSDK.h
//  AotterTrekSDK
//
//  Umbrella header of the AotterTrekSDK module and declaration of its entry class (same name as the module).
//  Quoted imports: they resolve next to this file both in the framework's Headers/ and when the demo builds from source.
//

#import <UIKit/UIKit.h>

// TK core (the 4.2.x API, kept for compatibility)
#import "AotterTrek.h"
#import "TKTracker.h"
#import "TKAdNative.h"
#import "TKAdManager.h"
#import "TKEnumHeaders.h"
#import "TKAdSuprAd.h"
#import "TKAdError.h"
#import "TKNativeAdConstant.h"

// ATK API (5.0)
#import "ATKError.h"
#import "ATKUser.h"
#import "ATKAdRequest.h"
#import "ATKNativeAdData.h"
#import "ATKAdLoaderListener.h"
#import "ATKAdLoaderDelegate.h"
#import "ATKAdLoader.h"
#import "ATKMediaView.h"
#import "ATKNativeAdView.h"
#import "ATKBannerAdView.h"
#import "ATKTracker.h"

//! Project version number for AotterTrekSDK.
FOUNDATION_EXPORT double AotterTrekSDKVersionNumber;

//! Project version string for AotterTrekSDK.
FOUNDATION_EXPORT const unsigned char AotterTrekSDKVersionString[];

NS_ASSUME_NONNULL_BEGIN

/// How much the SDK logs. Off (None) in every build unless the host turns it on. Some output prints whatever the
/// level, for example the start-up banner and integration warnings.
typedef NS_ENUM(NSInteger, ATKLogLevel) {
    ATKLogLevelNone = 0,
    /// Warnings and errors.
    ATKLogLevelNormal,
    /// Everything, including per-request detail.
    ATKLogLevelDetail,
};


/// SDK entry point. Initialize once with the clientID from the Trek console; mediation adapters call
/// initSDKIfNeeded:error: and only fill in a missing initialization.
@interface AotterTrekSDK : NSObject

+ (AotterTrekSDK *)sharedInstance;

/// Initializes the SDK. Calling it with an empty clientID, or again with the same one, is a no-op; a different clientID
/// replaces the current one. Unless the call is a no-op, it clears the MyApp client id for the rest of the app session
/// (initSDKIfNeeded:error: too, when the SDK is not initialized yet and a non-empty clientID is given). An app that
/// also uses MyApp calls AotterTrek initTrekServiceWithClientId:secret:myAppClientId:myAppClientSecret: instead, before
/// anything else initializes the SDK (a mediation adapter does when the ad network starts or loads its first ad).
- (void)initSDK:(NSString *)clientID;
/// Initializes only when the SDK is not initialized yet. Returns NO with ATKErrorClientIdMismatch when the SDK is
/// already initialized with another clientID, or ATKErrorNotInitialized when nothing is initialized and clientID is
/// empty or the core does not accept it. When it initializes, it clears the MyApp client id like initSDK:.
- (BOOL)initSDKIfNeeded:(nullable NSString *)clientID error:(NSError * _Nullable * _Nullable)error NS_SWIFT_NAME(initSDKIfNeeded(clientID:));

@property (nonatomic, readonly, getter=isInitialized) BOOL initialized;
@property (nonatomic, readonly, nullable) NSString *currentClientID;

- (void)setCurrentUser:(ATKUser *)user;
- (void)removeCurrentUser;

+ (NSString *)sdkVersion;
+ (NSString *)sdkVersionCode;
+ (void)setLogLevel:(ATKLogLevel)level;
/// Tells every Native Multimedia Ad shown in an ATKMediaView in a window that the page moved (parallax creatives),
/// also in an ATKBannerAdView or through AdMob or MAX. The recommended way to move these creatives: call it from
/// scrollViewDidScroll, or wherever your page moves the ad. An ad is told only when its position changed since it was
/// last told (by this call, ATKNativeAdView's or ATKBannerAdView's notifyAdScrolled, or the automatic following below)
/// or since its view was bound or entered a window. An HTML5 creative is told too but does nothing with it. A VAST
/// video is not reached, and neither is an ad whose media view is not an ATKMediaView: call notifyAdScrolled on its
/// ATKNativeAdView instead (an ad bound without an ATKNativeAdView needs an ATKMediaView to be reached). Any thread:
/// off the main thread it returns at once and the work follows on the main thread.
+ (void)notifyAdScrolled;
/// Experimental, NO by default; set it on the main thread, before loading ads. When YES, an ATKMediaView showing a
/// Native Multimedia Ad other than a VAST video (an HTML5 creative too) observes the contentOffset of every
/// UIScrollView above it (key-value observing) while it is in a window, and tells the ad when its position in the
/// window changed, so pages that scroll that way need no notifyAdScrolled. Key-value observing changes the runtime
/// class of those scroll views, so other code that changes the class of an object can fail on them: RxCocoa's
/// sentMessage and methodInvoked report an error for such a scroll view unless they were set up on it first.
/// A media view stops observing when its ad is unbound or destroyed or the view leaves the window; when its ad is
/// released without being unbound or destroyed, it stops soon after, from the main queue. Turning the switch on or off
/// reaches a media view already following an ad at the next +[AotterTrekSDK notifyAdScrolled] (not the views' own
/// notifyAdScrolled), when the view moves to another window or superview, or when an ad is bound to it again; until
/// then the view keeps what it observes, and those observations keep telling the ad. After moving a view that holds an
/// ad under another scroll view within the same window, call +[AotterTrekSDK notifyAdScrolled] once.
@property (class, nonatomic) BOOL followsScrollingAutomatically;

@end

NS_ASSUME_NONNULL_END
