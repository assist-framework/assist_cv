# Get started with OpenCV

[Overview](README.md) · [Component guide](components.md)

Assist scenes use `@plugins` to load plugins, `@assist` to create components, `~` for links, and `=` to set parameters.

## 1. Load an image and apply two filters

```ts
@plugins:
    assist_cv
@assist:
    Input : OpenCVImageFileSource
        .filename = path/to/image.png

    Blur : OpenCVGaussianFilter
        .in ~ Input.image
        .winsize = 3 3

    Edges : OpenCVCannyFilter
        .in ~ Blur.out
        .range = 80 250
```

Replace `path/to/image.png` with an existing image. `Edges.out` holds the resulting image for another filter, a renderer or an exporter. The file source produces its image on validation and when its filename changes.

## 2. Play a video and display it in 3D

This arrangement follows a native example from the Assist scene collection:

```ts
@plugins:
    assist_cv, assist_image
@assist:
    Clock : RTScheduler
        .ellapsed = 40

    Video : OpenCVVideoStreamer
        .Filename = Assets/OpenCV/filter-demo.mp4
        .scheduler ~ Clock.signal

    DisplayPlane : ImagePlaneCorners
        .center = 0 0 0
        .size = 1 1
        .orientation = 0 0 0 1

    VideoImage : TextureRendering
        .inputImage ~ Video.image
        .corners ~ DisplayPlane.corners
        .bgr = true
```

`Clock` drives the video streamer. The renderer comes from `assist_image` and needs **both** the image and its display corners. The asset path must exist in your setup.

## 3. Use a camera instead of a video

Keep the same clock and replace the source with:

```ts
    Camera : OpenCVCameraStreamer
        .cameraID = 0
        .scheduler ~ Clock.signal
```

Then connect the consumer to `Camera.image` instead of `Video.image`. The camera can change the channel order using `colorSpaceConvert` (default 4, BGR to RGB); adjust `TextureRendering.bgr` accordingly.

## Useful reminders

- **Images and geometry are separate.** A `TextureRendering` surface needs a `corners` producer from `assist_image`.
- **Filters are easy to chain.** Connect the next `.in` to the previous `.out`.
- **Streams need a scheduler.** File images usually do not.
- **For export**, connect an image to `OpenCVPNGFileExport.in` or `OpenCVVideoFileExport.in` and drive its `scheduler` signal. Set `filename`, `save` and, for video, `fps`.
- **For tracking and calibration**, connect the required point vectors and matrix data as well as the images; an image connection alone is insufficient.
