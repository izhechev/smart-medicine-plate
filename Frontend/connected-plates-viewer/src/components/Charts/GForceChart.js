import React from 'react';
import {
  Chart as ChartJS,
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend,
  TimeScale
} from 'chart.js';
import { Line } from 'react-chartjs-2';
import zoomPlugin from 'chartjs-plugin-zoom';
import 'chartjs-adapter-moment';
import { Button, Card, Text } from '@mantine/core';
import { IconRefresh } from '@tabler/icons';

const testData = [{
  "x": "2022-11-05T00:13:37Z",
  "y": 1.22
}, {
  "x": "2022-11-06T03:03:22Z",
  "y": 1.14
}, {
  "x": "2022-11-12T09:25:41Z",
  "y": 0.13
}, {
  "x": "2022-11-26T23:13:40Z",
  "y": 0.2
}, {
  "x": "2022-11-14T10:33:00Z",
  "y": 0.06
}, {
  "x": "2022-11-05T10:39:00Z",
  "y": 0.79
}, {
  "x": "2022-11-22T19:05:34Z",
  "y": 1.85
}, {
  "x": "2022-11-06T13:37:52Z",
  "y": 1.35
}, {
  "x": "2022-11-10T09:25:29Z",
  "y": 0.87
}, {
  "x": "2022-11-02T03:03:45Z",
  "y": 1.44
}, {
  "x": "2022-11-01T21:26:15Z",
  "y": 1.3
}, {
  "x": "2022-11-21T09:48:13Z",
  "y": 0.01
}, {
  "x": "2022-11-01T16:49:18Z",
  "y": 1.55
}, {
  "x": "2022-11-03T09:37:22Z",
  "y": 0.69
}, {
  "x": "2022-11-09T14:34:57Z",
  "y": 1.04
}, {
  "x": "2022-11-23T16:49:52Z",
  "y": 1.01
}, {
  "x": "2022-11-23T08:30:38Z",
  "y": 0.2
}, {
  "x": "2022-11-07T18:19:54Z",
  "y": 1.89
}, {
  "x": "2022-11-15T10:24:06Z",
  "y": 1.98
}, {
  "x": "2022-11-07T07:54:30Z",
  "y": 1.15
}, {
  "x": "2022-11-26T09:12:10Z",
  "y": 0.5
}, {
  "x": "2022-11-02T21:26:43Z",
  "y": 1.48
}, {
  "x": "2022-11-01T14:08:40Z",
  "y": 0.5
}, {
  "x": "2022-11-28T09:20:47Z",
  "y": 0.5
}, {
  "x": "2022-11-24T02:16:06Z",
  "y": 0.63
}, {
  "x": "2022-11-29T17:11:08Z",
  "y": 0.19
}, {
  "x": "2022-11-03T10:50:16Z",
  "y": 0.11
}, {
  "x": "2022-11-10T14:12:18Z",
  "y": 1.04
}, {
  "x": "2022-11-01T20:50:02Z",
  "y": 1.75
}, {
  "x": "2022-11-05T21:30:09Z",
  "y": 0.9
}, {
  "x": "2022-11-17T07:09:26Z",
  "y": 0.96
}, {
  "x": "2022-11-10T20:05:13Z",
  "y": 0.17
}, {
  "x": "2022-11-14T21:43:46Z",
  "y": 1.25
}, {
  "x": "2022-11-29T20:16:27Z",
  "y": 1.55
}, {
  "x": "2022-11-22T16:40:30Z",
  "y": 1.23
}, {
  "x": "2022-11-27T00:38:40Z",
  "y": 1.78
}, {
  "x": "2022-11-15T02:49:46Z",
  "y": 0.64
}, {
  "x": "2022-11-23T17:29:19Z",
  "y": 1.92
}, {
  "x": "2022-11-28T04:08:57Z",
  "y": 0.28
}, {
  "x": "2022-11-29T05:13:00Z",
  "y": 0.92
}, {
  "x": "2022-11-22T09:23:54Z",
  "y": 0.72
}, {
  "x": "2022-11-21T12:04:49Z",
  "y": 1.11
}, {
  "x": "2022-11-21T02:57:10Z",
  "y": 1.79
}, {
  "x": "2022-11-15T04:07:31Z",
  "y": 1.76
}, {
  "x": "2022-11-04T20:29:27Z",
  "y": 1.63
}, {
  "x": "2022-11-25T04:02:01Z",
  "y": 0.7
}, {
  "x": "2022-11-09T16:15:11Z",
  "y": 0.91
}, {
  "x": "2022-11-01T19:23:56Z",
  "y": 0.71
}, {
  "x": "2022-11-29T20:13:33Z",
  "y": 0.9
}, {
  "x": "2022-11-12T01:12:35Z",
  "y": 1.22
}, {
  "x": "2022-11-24T14:55:28Z",
  "y": 1.66
}, {
  "x": "2022-11-25T05:19:13Z",
  "y": 1.7
}, {
  "x": "2022-11-15T21:19:11Z",
  "y": 0.88
}, {
  "x": "2022-11-24T11:50:48Z",
  "y": 1.85
}, {
  "x": "2022-11-03T00:24:38Z",
  "y": 0.94
}, {
  "x": "2022-11-07T09:10:31Z",
  "y": 0.2
}, {
  "x": "2022-11-18T09:20:22Z",
  "y": 0.57
}, {
  "x": "2022-11-04T08:16:52Z",
  "y": 1.6
}, {
  "x": "2022-11-27T13:30:02Z",
  "y": 0.48
}, {
  "x": "2022-11-19T23:28:34Z",
  "y": 1.64
}, {
  "x": "2022-11-14T19:33:09Z",
  "y": 0.14
}, {
  "x": "2022-11-14T20:14:19Z",
  "y": 0.29
}, {
  "x": "2022-11-10T15:35:10Z",
  "y": 0.14
}, {
  "x": "2022-11-12T00:02:47Z",
  "y": 0.77
}, {
  "x": "2022-11-13T07:48:42Z",
  "y": 0.42
}, {
  "x": "2022-11-20T16:30:16Z",
  "y": 1.32
}, {
  "x": "2022-11-25T18:13:48Z",
  "y": 0.97
}, {
  "x": "2022-11-20T21:34:04Z",
  "y": 0.48
}, {
  "x": "2022-11-17T07:40:44Z",
  "y": 0.76
}, {
  "x": "2022-11-05T17:36:27Z",
  "y": 0.72
}, {
  "x": "2022-11-01T13:45:15Z",
  "y": 1.31
}, {
  "x": "2022-11-24T08:28:32Z",
  "y": 1.8
}, {
  "x": "2022-11-07T11:15:44Z",
  "y": 0.06
}, {
  "x": "2022-11-17T20:32:36Z",
  "y": 0.05
}, {
  "x": "2022-11-01T04:41:41Z",
  "y": 1.83
}, {
  "x": "2022-11-08T18:37:44Z",
  "y": 1.78
}, {
  "x": "2022-11-08T19:19:18Z",
  "y": 1.28
}, {
  "x": "2022-11-12T03:43:03Z",
  "y": 1.79
}, {
  "x": "2022-11-25T01:07:59Z",
  "y": 1.93
}, {
  "x": "2022-11-01T19:07:06Z",
  "y": 1.18
}, {
  "x": "2022-11-23T09:12:59Z",
  "y": 1.86
}, {
  "x": "2022-11-04T03:17:06Z",
  "y": 1.04
}, {
  "x": "2022-11-07T13:59:54Z",
  "y": 1.68
}, {
  "x": "2022-11-20T20:40:48Z",
  "y": 1.52
}, {
  "x": "2022-11-14T22:15:09Z",
  "y": 0.52
}, {
  "x": "2022-11-19T02:47:02Z",
  "y": 1.19
}, {
  "x": "2022-11-16T11:03:21Z",
  "y": 1.92
}, {
  "x": "2022-11-10T23:32:59Z",
  "y": 1.11
}, {
  "x": "2022-11-18T00:44:26Z",
  "y": 1.47
}, {
  "x": "2022-11-09T20:18:50Z",
  "y": 1.85
}, {
  "x": "2022-11-03T17:52:19Z",
  "y": 0.79
}, {
  "x": "2022-11-08T20:18:06Z",
  "y": 0.45
}, {
  "x": "2022-11-17T16:00:19Z",
  "y": 1.61
}, {
  "x": "2022-11-06T15:20:28Z",
  "y": 1.77
}, {
  "x": "2022-11-25T23:58:28Z",
  "y": 1.85
}, {
  "x": "2022-11-12T12:08:32Z",
  "y": 1.01
}, {
  "x": "2022-11-06T11:07:45Z",
  "y": 1.54
}, {
  "x": "2022-11-29T03:18:36Z",
  "y": 1.58
}, {
  "x": "2022-11-10T04:31:59Z",
  "y": 1.52
}, {
  "x": "2022-11-29T13:42:38Z",
  "y": 1.71
}];

  testData.sort(function(a,b){
    return new Date(b.x) - new Date(a.x);
  });

ChartJS.register(
    zoomPlugin,
  CategoryScale,
  LinearScale,
  PointElement,
  LineElement,
  Title,
  Tooltip,
  Legend,
  TimeScale
);

export const options = {
    type: 'line',
    scales: {
        x: {  
            type: 'time',
            title: {
              display: true,
              text: 'Timestamp'
            },
            time: {
                min: new Date(testData[0].x).getTime(),
                max: new Date(testData[testData.length - 1].x).getTime(),
                tooltipFormat: "YYYY-MM-DD HH:mm",
                displayFormats: {
                    millisecond: "HH:mm:ss.SSS",
                    second: "HH:mm:ss",
                    minute: "dd HH:mm",
                    hour: "dd HH:mm",
                  },
            }
          },
        y: {
          title: {
            display: true,
            text: 'G-Force (g)'
          }
        }
      },     
  responsive: true,
  plugins: {
    legend: {
      position: 'top',
    },
    title: {
      display: true,
      text: 'G-Force chart',
    },
    zoom: {
        zoom: {
          wheel: {
            enabled: true // SET SCROOL ZOOM TO TRUE
          },
          mode: "x",
          speed: 0.1
        },
        pan: {
          enabled: true,
          mode: "x",
        }
      },
  },
  interaction : {
    axis: 'xy',
    mode: 'nearest',
    intersect: false
  },
};

export const data = {
    labels: testData.map(row => row.x),
  datasets: [
    {
      label: 'G-Force',
      data: testData.map(row => row.y),
      borderColor: '#f57a16',
      backgroundColor: '#f5b47f',
    },
  ],
};

export function GForceChart(props) {
    const chartRef = React.useRef(null);

    const handleResetZoom = () => {
      if (chartRef && chartRef.current) {
        chartRef.current.resetZoom();
      }
    };

  return (
    <div>
    <Card withBorder radius='md' shadow='md'>
        <div style={{width: 540}}>
            <Line ref={chartRef} options={options} data={data} />      
        </div>
        <div style={{display: 'flex', gap: '0.6em'}}>
          <Button leftIcon={<IconRefresh />} onClick={handleResetZoom}>Reset zoom</Button>
          {props.error ? <Text color='red'>An error was detected with this sensor. Please check it.</Text> : null}
        </div>
    </Card>
    </div>
  );
}
