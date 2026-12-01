import argparse
import os
import cv2

def main():
    p = argparse.ArgumentParser(description="YOLOv3-Tiny live rover vision")
    p.add_argument("--stream", required=True)
    p.add_argument("--cfg", default="models/yolov3-tiny.cfg")
    p.add_argument("--weights", default="models/yolov3-tiny.weights")
    p.add_argument("--names", default="models/coco.names")
    p.add_argument("--confidence", type=float, default=0.45)
    p.add_argument("--nms", type=float, default=0.40)
    a = p.parse_args()

    for f in (a.cfg, a.weights, a.names):
        if not os.path.isfile(f):
            raise FileNotFoundError(f"Missing model file: {f}")
    with open(a.names, encoding="utf-8") as f:
        labels = [line.strip() for line in f if line.strip()]

    net = cv2.dnn.readNetFromDarknet(a.cfg, a.weights)
    layer_names = net.getLayerNames()
    output_layers = [layer_names[i - 1] for i in net.getUnconnectedOutLayers().flatten()]
    cap = cv2.VideoCapture(a.stream)
    if not cap.isOpened():
        raise RuntimeError("Cannot open camera stream; check URL and network.")

    print("Press q in the video window to quit.")
    while True:
        ok, frame = cap.read()
        if not ok:
            print("Frame read failed; retrying")
            continue
        h, w = frame.shape[:2]
        blob = cv2.dnn.blobFromImage(frame, 1/255.0, (416,416), swapRB=True, crop=False)
        net.setInput(blob)
        outputs = net.forward(output_layers)
        boxes, scores, class_ids = [], [], []
        for output in outputs:
            for det in output:
                class_id = int(det[5:].argmax())
                confidence = float(det[5:][class_id])
                if confidence >= a.confidence:
                    cx, cy = int(det[0]*w), int(det[1]*h)
                    bw, bh = int(det[2]*w), int(det[3]*h)
                    boxes.append([cx-bw//2, cy-bh//2, bw, bh])
                    scores.append(confidence)
                    class_ids.append(class_id)
        indices = cv2.dnn.NMSBoxes(boxes, scores, a.confidence, a.nms)
        if len(indices):
            for i in indices.flatten():
                x,y,bw,bh = boxes[i]
                name = labels[class_ids[i]] if class_ids[i] < len(labels) else str(class_ids[i])
                cv2.rectangle(frame,(x,y),(x+bw,y+bh),(0,220,0),2)
                cv2.putText(frame,f"{name}: {scores[i]:.2f}",(x,max(20,y-8)),
                            cv2.FONT_HERSHEY_SIMPLEX,0.55,(0,220,0),2)
        cv2.imshow("AI Surveillance Rover - YOLOv3-Tiny", frame)
        if cv2.waitKey(1) & 0xFF == ord("q"):
            break
    cap.release()
    cv2.destroyAllWindows()

if __name__ == "__main__":
    main()
