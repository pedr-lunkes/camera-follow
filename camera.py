import cv2 as cv
from ultralytics import YOLO

model = YOLO("yolo11n.pt")

# results = model(show = True, source=0, stream=True)

cap = cv.VideoCapture(2)

while True:
    ret, frame = cap.read()
    # cv.imshow('window', frame)
    results = model(source=frame, imgsz=480, conf=0.4, classes=[0])
    cv.imshow("Camera", results[0].plot())

    if cv.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv.destroyAllWindows()
