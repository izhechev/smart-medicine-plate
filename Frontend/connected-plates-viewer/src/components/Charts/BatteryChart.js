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

const testData =  [
  {
    "x": "2022-11-29T20:16:27Z",
    "y": 26
  },
  {
    "x": "2022-11-29T20:13:33Z",
    "y": 28
  },
  {
    "x": "2022-11-29T17:11:08Z",
    "y": 32
  },
  {
    "x": "2022-11-29T13:42:38Z",
    "y": 36
  },
  {
    "x": "2022-11-29T05:13:00Z",
    "y": 40
  },
  {
    "x": "2022-11-29T03:18:36Z",
    "y": 44
  },
  {
    "x": "2022-11-28T09:20:47Z",
    "y": 48
  },
  {
    "x": "2022-11-28T04:08:57Z",
    "y": 52
  },
  {
    "x": "2022-11-27T13:30:02Z",
    "y": 57
  },
  {
    "x": "2022-11-27T00:38:40Z",
    "y": 60
  },
  {
    "x": "2022-11-26T23:13:40Z",
    "y": 64
  },
  {
    "x": "2022-11-26T09:12:10Z",
    "y": 68
  },
  {
    "x": "2022-11-25T23:58:28Z",
    "y": 73
  },
  {
    "x": "2022-11-25T18:13:48Z",
    "y": 77
  },
  {
    "x": "2022-11-25T05:19:13Z",
    "y": 80
  },
  {
    "x": "2022-11-25T04:02:01Z",
    "y": 85
  },
  {
    "x": "2022-11-25T01:07:59Z",
    "y": 88
  },
  {
    "x": "2022-11-24T14:55:28Z",
    "y": 93
  },
  {
    "x": "2022-11-24T11:50:48Z",
    "y": 96
  },
  {
    "x": "2022-11-24T08:28:32Z",
    "y": 100
  },
  {
    "x": "2022-11-24T02:16:06Z",
    "y": 14
  },
  {
    "x": "2022-11-23T17:29:19Z",
    "y": 17
  },
  {
    "x": "2022-11-23T16:49:52Z",
    "y": 22
  },
  {
    "x": "2022-11-23T09:12:59Z",
    "y": 26
  },
  {
    "x": "2022-11-23T08:30:38Z",
    "y": 29
  },
  {
    "x": "2022-11-22T19:05:34Z",
    "y": 33
  },
  {
    "x": "2022-11-22T16:40:30Z",
    "y": 37
  },
  {
    "x": "2022-11-22T09:23:54Z",
    "y": 40
  },
  {
    "x": "2022-11-21T12:04:49Z",
    "y": 45
  },
  {
    "x": "2022-11-21T09:48:13Z",
    "y": 49
  },
  {
    "x": "2022-11-21T02:57:10Z",
    "y": 54
  },
  {
    "x": "2022-11-20T21:34:04Z",
    "y": 58
  },
  {
    "x": "2022-11-20T20:40:48Z",
    "y": 62
  },
  {
    "x": "2022-11-20T16:30:16Z",
    "y": 67
  },
  {
    "x": "2022-11-19T23:28:34Z",
    "y": 72
  },
  {
    "x": "2022-11-19T02:47:02Z",
    "y": 76
  },
  {
    "x": "2022-11-18T09:20:22Z",
    "y": 80
  },
  {
    "x": "2022-11-18T00:44:26Z",
    "y": 84
  },
  {
    "x": "2022-11-17T20:32:36Z",
    "y": 89
  },
  {
    "x": "2022-11-17T16:00:19Z",
    "y": 94
  },
  {
    "x": "2022-11-17T07:40:44Z",
    "y": 100
  },
  {
    "x": "2022-11-17T07:09:26Z",
    "y": 13
  },
  {
    "x": "2022-11-16T11:03:21Z",
    "y": 17
  },
  {
    "x": "2022-11-15T21:19:11Z",
    "y": 22
  },
  {
    "x": "2022-11-15T10:24:06Z",
    "y": 27
  },
  {
    "x": "2022-11-15T04:07:31Z",
    "y": 33
  },
  {
    "x": "2022-11-15T02:49:46Z",
    "y": 37
  },
  {
    "x": "2022-11-14T22:15:09Z",
    "y": 41
  },
  {
    "x": "2022-11-14T21:43:46Z",
    "y": 46
  },
  {
    "x": "2022-11-14T20:14:19Z",
    "y": 52
  },
  {
    "x": "2022-11-14T19:33:09Z",
    "y": 58
  },
  {
    "x": "2022-11-14T10:33:00Z",
    "y": 62
  },
  {
    "x": "2022-11-13T07:48:42Z",
    "y": 67
  },
  {
    "x": "2022-11-12T12:08:32Z",
    "y": 72
  },
  {
    "x": "2022-11-12T09:25:41Z",
    "y": 76
  },
  {
    "x": "2022-11-12T03:43:03Z",
    "y": 80
  },
  {
    "x": "2022-11-12T01:12:35Z",
    "y": 84
  },
  {
    "x": "2022-11-12T00:02:47Z",
    "y": 88
  },
  {
    "x": "2022-11-10T23:32:59Z",
    "y": 92
  },
  {
    "x": "2022-11-10T20:05:13Z",
    "y": 98
  },
  {
    "x": "2022-11-10T15:35:10Z",
    "y": 100
  },
  {
    "x": "2022-11-10T14:12:18Z",
    "y": 4
  },
  {
    "x": "2022-11-10T09:25:29Z",
    "y": 8
  },
  {
    "x": "2022-11-10T04:31:59Z",
    "y": 11
  },
  {
    "x": "2022-11-09T20:18:50Z",
    "y": 16
  },
  {
    "x": "2022-11-09T16:15:11Z",
    "y": 21
  },
  {
    "x": "2022-11-09T14:34:57Z",
    "y": 24
  },
  {
    "x": "2022-11-08T20:18:06Z",
    "y": 29
  },
  {
    "x": "2022-11-08T19:19:18Z",
    "y": 33
  },
  {
    "x": "2022-11-08T18:37:44Z",
    "y": 40
  },
  {
    "x": "2022-11-07T18:19:54Z",
    "y": 44
  },
  {
    "x": "2022-11-07T13:59:54Z",
    "y": 48
  },
  {
    "x": "2022-11-07T11:15:44Z",
    "y": 51
  },
  {
    "x": "2022-11-07T09:10:31Z",
    "y": 56
  },
  {
    "x": "2022-11-07T07:54:30Z",
    "y": 60
  },
  {
    "x": "2022-11-06T15:20:28Z",
    "y": 64
  },
  {
    "x": "2022-11-06T13:37:52Z",
    "y": 70
  },
  {
    "x": "2022-11-06T11:07:45Z",
    "y": 74
  },
  {
    "x": "2022-11-06T03:03:22Z",
    "y": 81
  },
  {
    "x": "2022-11-05T21:30:09Z",
    "y": 88
  },
  {
    "x": "2022-11-05T17:36:27Z",
    "y": 91
  },
  {
    "x": "2022-11-05T10:39:00Z",
    "y": 95
  },
  {
    "x": "2022-11-05T00:13:37Z",
    "y": 100
  },
  {
    "x": "2022-11-04T20:29:27Z",
    "y": 8
  },
  {
    "x": "2022-11-04T08:16:52Z",
    "y": 12
  },
  {
    "x": "2022-11-04T03:17:06Z",
    "y": 17
  },
  {
    "x": "2022-11-03T17:52:19Z",
    "y": 22
  },
  {
    "x": "2022-11-03T10:50:16Z",
    "y": 28
  },
  {
    "x": "2022-11-03T09:37:22Z",
    "y": 32
  },
  {
    "x": "2022-11-03T00:24:38Z",
    "y": 37
  },
  {
    "x": "2022-11-02T21:26:43Z",
    "y": 41
  },
  {
    "x": "2022-11-02T03:03:45Z",
    "y": 49
  },
  {
    "x": "2022-11-01T21:26:15Z",
    "y": 64
  },
  {
    "x": "2022-11-01T20:50:02Z",
    "y": 67
  },
  {
    "x": "2022-11-01T19:23:56Z",
    "y": 72
  },
  {
    "x": "2022-11-01T19:07:06Z",
    "y": 77
  },
  {
    "x": "2022-11-01T16:49:18Z",
    "y": 83
  },
  {
    "x": "2022-11-01T14:08:40Z",
    "y": 88
  },
  {
    "x": "2022-11-01T13:45:15Z",
    "y": 92
  },
  {
    "x": "2022-11-01T04:41:41Z",
    "y": 100
  }
];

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
            text: 'Battery level (%)'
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
      text: 'Battery level chart',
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
  elements: {
    point:{
        radius: 0
    }
},
interaction : {
  axis: 'xy',
  mode: 'nearest',
  intersect: false
},
};

let chartColors = window.chartColors;
let gradient = null;
let width = null;
let height = null;

export const data = {
    labels: testData.map(row => row.x),
  datasets: [
    {
      label: 'Battery level',
      data: testData.map(row => row.y),
      borderColor: function(context) {
        var chartArea = context.chart.chartArea;

        if (!chartArea) {
          // This case happens on initial chart load
          return null;
        }

        var chartWidth = chartArea.right - chartArea.left;
        var chartHeight = chartArea.bottom - chartArea.top;
        if (gradient === null || width !== chartWidth || height !== chartHeight) {
          // Create the gradient because this is either the first render
          // or the size of the chart has changed
          width = chartWidth;
          height = chartHeight;
          var ctx = context.chart.ctx;
          gradient = ctx.createLinearGradient(0, chartArea.bottom, 0, chartArea.top);
          gradient.addColorStop(0, '#ff0d00');
          gradient.addColorStop(0.5, 'yellow');
          gradient.addColorStop(1, '#77DD77');
        }

        return gradient;
      },
    },
  ],
};

function export2txt() {
  const originalData = {
    members: testData
  };

  const a = document.createElement("a");
  a.href = URL.createObjectURL(new Blob([JSON.stringify(originalData, null, 2)], {
    type: "text/plain"
  }));
  a.setAttribute("download", "data.txt");
  document.body.appendChild(a);
  a.click();
  document.body.removeChild(a);
}


export function BatteryChart(props) {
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
