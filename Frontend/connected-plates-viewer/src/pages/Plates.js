import { Title } from "@mantine/core";
import { useState, useEffect } from "react";
import NewPlateModal from "../components/Modal/NewPlateModal";
import PlateGrid from "../components/Plates/PlateGrid";
import useAxiosPrivate from '../hooks/useAxiosPrivate';

const Plates = () => {
  const[opened, setOpened] = useState(false);
  const[plates, setPlates] = useState(null);
  const axiosPrivate = useAxiosPrivate();

  useEffect(() => {
    getPlates();
  }, []);

  async function getPlates() {
    let result = await axiosPrivate.get('/plates');
    setPlates(result.data);
  }

    return (
      <div>
        <Title style={{marginBottom: '1%'}}>All plates</Title>
        <NewPlateModal refresh={getPlates} opened={opened} setOpened={setOpened} />
        <PlateGrid refresh={getPlates} plates={plates} setOpened={setOpened} />
      </div>
    )
  };
  
  export default Plates;